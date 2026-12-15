// NOTE(nasr): struct member completion, a standalone component.
//
// Given a cursor right after `expr.` or `expr->` (optionally with a partly typed field name),
// it resolves the struct type of `expr` heuristically and returns the matching field names.
// It is token based and only runs in C/C++ buffers. It shares no code with the struct
// position-context feature, so either can be refactored on its own.
//
// Resolution:
//  1. chain   walk back from the cursor over `a.b[i]->c.` collecting the root `a` and fields
//             [b, c]. the root can also be a free function call `get()->`, a cast
//             `((Foo *)p)->` or a deref `(*p).`
//  2. root    variable: the nearest earlier declaration `Type a` / `Type *a` in scope (blocks
//             that already closed are skipped) whose type resolves to a struct, else a global
//             from the code index. call: the function's return type. cast: the cast type
//  3. struct  the code index type note for `Type` -> its `{...}` body, following typedefs,
//             plus the fields of its base classes
//  4. fields  identifiers that end a declarator at the struct's own level (members of
//             anonymous struct/union are included); every chain step resolves the next
//             field's type the same way
//
// API
//  member_complete_query(app, arena, buffer, pos)   what can be completed at pos
//  nasr_complete                                    Tab: members when they resolve, else word_complete
//
// Cost: one backward token scan to find the declaration plus a walk over the code index
// notes per chain step. Callers that run every frame should cache on buffer/pos/history.

#define MEMBER_COMPLETE_MAX_CHAIN      8
#define MEMBER_COMPLETE_MAX_FIELDS     256
#define MEMBER_COMPLETE_MAX_NEEDLE     128
#define MEMBER_COMPLETE_SCAN_LIMIT     200000
#define MEMBER_COMPLETE_TYPEDEF_DEPTH  4
#define MEMBER_COMPLETE_MAX_TRIES      8   // declarations / globals / functions tried per root
#define MEMBER_COMPLETE_MAX_BASES      4
#define MEMBER_COMPLETE_BASE_DEPTH     3

struct Member_Complete{
 b32 resolved;              // the expression before the cursor resolved to a struct
 Range_i64 needle;          // the partly typed field name, may be empty
 String_Const_u8 *matches;  // fields starting with the needle (case-insensitive), in order
 i32 match_count;
};

struct Member_Complete_Field{
 String_Const_u8 name;
 String_Const_u8 type;      // empty when the type isn't a plain identifier
};

struct Member_Complete_Struct{
 Member_Complete_Field *fields;
 i32 count;
};

//- Token helpers

function b32
member_complete_is_access(Token *token){
 return(token != 0 && (token->sub_kind == TokenCppKind_Dot || token->sub_kind == TokenCppKind_Arrow));
}

function b32
member_complete_is_identifier(Token *token){
 return(token != 0 && token->sub_kind == TokenCppKind_Identifier);
}

// qualifiers between a type and a declarator name: `Type const *name`
function b32
member_complete_is_declarator_noise(Token *token){
 return(token != 0 && (token->sub_kind == TokenCppKind_Star  ||
                       token->sub_kind == TokenCppKind_And   ||
                       token->sub_kind == TokenCppKind_Const ||
                       token->sub_kind == TokenCppKind_Volatile));
}

function b32
member_complete_token_matches(Application_Links *app, Buffer_ID buffer, Token *token, String_Const_u8 str){
 u8 space[MEMBER_COMPLETE_MAX_NEEDLE];
 if(token == 0 || token->size != (i64)str.size || str.size > sizeof(space)){ return false; }
 if(!buffer_read_range(app, buffer, Ii64_size(token->pos, token->size), space)){ return false; }
 return(string_match(SCu8(space, str.size), str));
}

// whitespace and comments are skipped; returns the token moved to, 0 at either end
function Token*
member_complete_prev(Token_Iterator_Array *it){
 for(;;){
  if(!token_it_dec_all(it)){ return 0; }
  Token *token = token_it_read(it);
  if(token == 0){ return 0; }
  if(token->kind != TokenBaseKind_Whitespace && token->kind != TokenBaseKind_Comment){ return token; }
 }
}

function Token*
member_complete_next(Token_Iterator_Array *it){
 for(;;){
  if(!token_it_inc_all(it)){ return 0; }
  Token *token = token_it_read(it);
  if(token == 0){ return 0; }
  if(token->kind != TokenBaseKind_Whitespace && token->kind != TokenBaseKind_Comment){ return token; }
 }
}

// `it` sits on a closing token; moves it back to the matching opening token
function b32
member_complete_skip_group_back(Token_Iterator_Array *it, i16 open_kind, i16 close_kind){
 Token *token = token_it_read(it);
 for(i32 nest = 0; token != 0; token = member_complete_prev(it)){
  if(token->sub_kind == close_kind){ nest += 1; }
  if(token->sub_kind == open_kind){ nest -= 1; if(nest == 0){ return true; } }
 }
 return false;
}

//- 1. chain

// what the chain starts from
typedef i32 Member_Complete_Root_Kind;
enum{
 MemberCompleteRoot_Name,   // a variable:            `p->`, `(*p).`
 MemberCompleteRoot_Call,   // a free function call:  `get_thing()->`
 MemberCompleteRoot_Type,   // a cast:                `((Foo *)p)->`
};

struct Member_Complete_Root{
 Member_Complete_Root_Kind kind;
 String_Const_u8 text;      // variable, function or type name
 i64 pos;                   // where the variable is used (Name only)
};

// `it` sits on the `)` right before an access operator: a call, a cast or a deref in parens
function b32
member_complete_paren_root(Application_Links *app, Arena *arena, Buffer_ID buffer, Token_Iterator_Array it,
                           Member_Complete_Root *root){
 i64 close_pos = token_it_read(&it)->pos;
 if(!member_complete_skip_group_back(&it, TokenCppKind_ParenOp, TokenCppKind_ParenCl)){ return false; }
 Token_Iterator_Array open = it;

 // `name(...)`: only a free function, `a.get()` would need method return types
 Token_Iterator_Array before = open;
 Token *prev = member_complete_prev(&before);
 if(member_complete_is_identifier(prev)){
  Token_Iterator_Array before_name = before;
  if(member_complete_is_access(member_complete_prev(&before_name))){ return false; }
  root->kind = MemberCompleteRoot_Call;
  root->text = push_token_lexeme(app, arena, buffer, prev);
  root->pos = prev->pos;
  return true;
 }

 Token_Iterator_Array in = open;
 Token *token = member_complete_next(&in);
 if(token == 0){ return false; }

 // `((Type *)expr)` / `((struct Type *)expr)`
 if(token->sub_kind == TokenCppKind_ParenOp){
  token = member_complete_next(&in);
  if(token != 0 && (token->sub_kind == TokenCppKind_Struct || token->sub_kind == TokenCppKind_Union ||
                    token->sub_kind == TokenCppKind_Class || token->sub_kind == TokenCppKind_Const)){
   token = member_complete_next(&in);
  }
  if(!member_complete_is_identifier(token)){ return false; }
  Token *type = token;
  token = member_complete_next(&in);
  while(member_complete_is_declarator_noise(token)){ token = member_complete_next(&in); }
  if(token == 0 || token->sub_kind != TokenCppKind_ParenCl){ return false; }
  root->kind = MemberCompleteRoot_Type;
  root->text = push_token_lexeme(app, arena, buffer, type);
  return true;
 }

 // `(*p)`
 if(token->sub_kind == TokenCppKind_Star){
  token = member_complete_next(&in);
  if(!member_complete_is_identifier(token)){ return false; }
  Token *name = token;
  token = member_complete_next(&in);
  if(token == 0 || token->pos != close_pos){ return false; }
  root->kind = MemberCompleteRoot_Name;
  root->text = push_token_lexeme(app, arena, buffer, name);
  root->pos = name->pos;
  return true;
 }
 return false;
}

// walks back from the access operator before `needle_min`; fills `root` and the field names
// after it (`chain`, in source order)
function b32
member_complete_parse_chain(Application_Links *app, Arena *arena, Buffer_ID buffer, Token_Array *tokens,
                            i64 needle_min, Member_Complete_Root *root, String_Const_u8 *chain, i32 *chain_count){
 if(needle_min <= 0){ return false; }
 Token_Iterator_Array it = token_iterator_pos(0, tokens, needle_min - 1);
 Token *token = token_it_read(&it);
 if(token != 0 && (token->kind == TokenBaseKind_Whitespace || token->kind == TokenBaseKind_Comment)){
  token = member_complete_prev(&it);
 }
 if(!member_complete_is_access(token)){ return false; }

 String_Const_u8 reversed[MEMBER_COMPLETE_MAX_CHAIN];
 i32 count = 0;
 b32 paren_root = false;
 while(member_complete_is_access(token)){
  token = member_complete_prev(&it);

  // skip index expressions: a[i][j].
  while(token != 0 && token->sub_kind == TokenCppKind_BrackCl){
   if(!member_complete_skip_group_back(&it, TokenCppKind_BrackOp, TokenCppKind_BrackCl)){ return false; }
   token = member_complete_prev(&it);
  }
  if(token == 0){ return false; }

  if(token->sub_kind == TokenCppKind_ParenCl){
   if(!member_complete_paren_root(app, arena, buffer, it, root)){ return false; }
   paren_root = true;
   break;
  }

  // `this->` isn't resolvable here
  if(!member_complete_is_identifier(token) || count == MEMBER_COMPLETE_MAX_CHAIN){ return false; }
  reversed[count++] = push_token_lexeme(app, arena, buffer, token);
  root->pos = token->pos;
  token = member_complete_prev(&it);
 }

 if(!paren_root){
  // the last name walked is the variable the chain starts from
  if(count == 0){ return false; }
  count -= 1;
  root->kind = MemberCompleteRoot_Name;
  root->text = reversed[count];
 }
 for(i32 i = 0; i < count; i += 1){ chain[i] = reversed[count - 1 - i]; }
 *chain_count = count;
 return true;
}

//- 2. root declaration

// `it` sits on a name token; returns the type right before it: `Type name`, `Type const *name`
function String_Const_u8
member_complete_type_before(Application_Links *app, Arena *arena, Buffer_ID buffer, Token_Iterator_Array it){
 Token *token = member_complete_prev(&it);
 while(member_complete_is_declarator_noise(token)){ token = member_complete_prev(&it); }
 if(!member_complete_is_identifier(token)){ return {}; }
 return(push_token_lexeme(app, arena, buffer, token));
}

// `it` sits on a name token; returns the declared type if this is a declaration of that name
function String_Const_u8
member_complete_declared_type(Application_Links *app, Arena *arena, Buffer_ID buffer, Token_Iterator_Array it){
 Token_Iterator_Array after = it;
 Token *next = member_complete_next(&after);
 if(next == 0){ return {}; }
 switch(next->sub_kind){
  case TokenCppKind_Semicolon: case TokenCppKind_Eq:      case TokenCppKind_Comma:
  case TokenCppKind_ParenCl:   case TokenCppKind_BrackOp: case TokenCppKind_Colon:
  case TokenCppKind_BraceOp: break;
  default: return {};
 }
 return(member_complete_type_before(app, arena, buffer, it));
}

function b32 member_complete_resolve_struct(Application_Links *app, Arena *arena, String_Const_u8 type, Member_Complete_Struct *out, i32 base_depth = 0);

// code index notes of `kind` named `name` across all buffers, at most `max`
struct Member_Complete_Note_Ref{ Buffer_ID buffer; Range_i64 pos; };

function i32
member_complete_find_notes(Application_Links *app, Code_Index_Note_Kind kind, String_Const_u8 name,
                           Member_Complete_Note_Ref *out, i32 max){
 i32 count = 0;
 code_index_lock();
 for(Buffer_ID b = get_buffer_next(app, 0, Access_Always); b != 0 && count < max;
     b = get_buffer_next(app, b, Access_Always)){
  Code_Index_File *file = code_index_get_file(b);
  if(file == 0){ continue; }
  for(i32 i = 0; i < file->note_array.count && count < max; i += 1){
   Code_Index_Note *note = file->note_array.ptrs[i];
   if(note->note_kind == kind && string_match(note->text, name)){
    out[count++] = {b, note->pos};
   }
  }
 }
 code_index_unlock();
 return(count);
}

// tries the type in front of each note (a global's declared type, a function's return type)
function b32
member_complete_resolve_notes(Application_Links *app, Arena *arena, Code_Index_Note_Kind kind, String_Const_u8 name,
                              Member_Complete_Struct *out){
 Member_Complete_Note_Ref notes[MEMBER_COMPLETE_MAX_TRIES];
 i32 count = member_complete_find_notes(app, kind, name, notes, ArrayCount(notes));
 for(i32 i = 0; i < count; i += 1){
  Token_Array tokens = get_token_array_from_buffer(app, notes[i].buffer);
  if(tokens.tokens == 0){ continue; }
  Token_Iterator_Array it = token_iterator_pos(0, &tokens, notes[i].pos.min);
  String_Const_u8 type = (kind == CodeIndexNote_Global ?
                          member_complete_declared_type(app, arena, notes[i].buffer, it) :
                          member_complete_type_before(app, arena, notes[i].buffer, it));
  if(type.size > 0 && member_complete_resolve_struct(app, arena, type, out)){ return true; }
 }
 return false;
}

// a variable: the nearest earlier declaration in scope whose type resolves to a struct, else a global
function b32
member_complete_resolve_name(Application_Links *app, Arena *arena, Buffer_ID buffer, Token_Array *tokens,
                             String_Const_u8 name, i64 use_pos, Member_Complete_Struct *out){
 // NOTE(nasr): blocks that closed before the use are out of scope, and so is the `(...)` right
 // in front of one (an earlier function's parameters, a finished `for(...)`). the block the use
 // sits in is just walked out of, so its own `(...)` header (this function's parameters) counts.
 Token_Iterator_Array it = token_iterator_pos(0, tokens, use_pos);
 i32 depth = 0;
 i32 tries = 0;
 for(i32 i = 0; i < MEMBER_COMPLETE_SCAN_LIMIT && tries < MEMBER_COMPLETE_MAX_TRIES; i += 1){
  Token *token = member_complete_prev(&it);
  if(token == 0){ break; }
  if(token->sub_kind == TokenCppKind_BraceCl){ depth += 1; continue; }
  if(token->sub_kind == TokenCppKind_BraceOp){
   if(depth > 0){
    depth -= 1;
    if(depth == 0){
     Token_Iterator_Array header = it;
     Token *prev = member_complete_prev(&header);
     if(prev != 0 && prev->sub_kind == TokenCppKind_ParenCl &&
        member_complete_skip_group_back(&header, TokenCppKind_ParenOp, TokenCppKind_ParenCl)){
      it = header;
     }
    }
   }
   continue;
  }
  if(depth > 0){ continue; }
  if(member_complete_is_identifier(token) && member_complete_token_matches(app, buffer, token, name)){
   String_Const_u8 type = member_complete_declared_type(app, arena, buffer, it);
   if(type.size > 0){
    tries += 1;
    if(member_complete_resolve_struct(app, arena, type, out)){ return true; }
   }
  }
 }

 // globals declared in other buffers, or later in this one
 return(member_complete_resolve_notes(app, arena, CodeIndexNote_Global, name, out));
}

function b32
member_complete_resolve_root(Application_Links *app, Arena *arena, Buffer_ID buffer, Token_Array *tokens,
                             Member_Complete_Root root, Member_Complete_Struct *out){
 switch(root.kind){
  case MemberCompleteRoot_Name: return(member_complete_resolve_name(app, arena, buffer, tokens, root.text, root.pos, out));
  case MemberCompleteRoot_Call: return(member_complete_resolve_notes(app, arena, CodeIndexNote_Function, root.text, out));
  case MemberCompleteRoot_Type: return(member_complete_resolve_struct(app, arena, root.text, out));
 }
 return false;
}

//- 3. struct lookup

struct Member_Complete_Body{
 Buffer_ID buffer;
 Range_i64 range;            // from `{` through `}`
 String_Const_u8 alias;      // set instead of range for `typedef X Name;`
 String_Const_u8 bases[MEMBER_COMPLETE_MAX_BASES];   // `struct Name : public A, B<T> {`
 i32 base_count;
};

// classifies the type note at `name`: a body after it, a body before it, or a typedef alias
function Member_Complete_Body
member_complete_body_at_note(Application_Links *app, Arena *arena, Buffer_ID buffer, Token_Array *tokens, Range_i64 name){
 Member_Complete_Body result = {};
 Token_Iterator_Array start = token_iterator_pos(0, tokens, name.min);

 // `struct Name {` or `struct Name : public Base, Other<T> {`
 // each base is the last identifier of its comma separated entry outside `<...>`
 Token_Iterator_Array it = start;
 String_Const_u8 base = {};
 i32 angle = 0;
 for(i32 i = 0; i < 64 && token_it_inc_non_whitespace(&it); i += 1){
  Token *token = token_it_read(&it);
  if(token == 0 || token->sub_kind == TokenCppKind_Semicolon || token->sub_kind == TokenCppKind_ParenOp){ break; }
  if(i > 0){
   if(token->sub_kind == TokenCppKind_Less){ angle += 1; }
   if(token->sub_kind == TokenCppKind_Grtr && angle > 0){ angle -= 1; }
   if(angle == 0){
    if(member_complete_is_identifier(token)){ base = push_token_lexeme(app, arena, buffer, token); }
    if((token->sub_kind == TokenCppKind_Comma || token->sub_kind == TokenCppKind_BraceOp) && base.size > 0){
     if(result.base_count < MEMBER_COMPLETE_MAX_BASES){ result.bases[result.base_count++] = base; }
     base = {};
    }
   }
  }
  if(token->sub_kind == TokenCppKind_BraceOp){
   i64 open = token->pos;
   for(i32 nest = 0;;){
    token = token_it_read(&it);
    if(token == 0){ return {}; }
    if(token->sub_kind == TokenCppKind_BraceOp){ nest += 1; }
    if(token->sub_kind == TokenCppKind_BraceCl){
     nest -= 1;
     if(nest == 0){
      result.buffer = buffer;
      result.range = Ii64(open, token->pos + token->size);
      return(result);
     }
    }
    if(!token_it_inc_non_whitespace(&it)){ return {}; }
   }
  }
  if(i == 0 && token->sub_kind != TokenCppKind_Colon){ break; }
 }

 // `typedef struct { ... } Name;` or `typedef X Name;`
 it = start;
 if(!token_it_dec_non_whitespace(&it)){ return {}; }
 Token *prev = token_it_read(&it);
 while(member_complete_is_declarator_noise(prev)){
  if(!token_it_dec_non_whitespace(&it)){ return {}; }
  prev = token_it_read(&it);
 }
 if(prev != 0 && prev->sub_kind == TokenCppKind_BraceCl){
  i64 close_end = prev->pos + prev->size;
  for(i32 nest = 0;;){
   if(prev->sub_kind == TokenCppKind_BraceCl){ nest += 1; }
   if(prev->sub_kind == TokenCppKind_BraceOp){
    nest -= 1;
    if(nest == 0){
     result.buffer = buffer;
     result.range = Ii64(prev->pos, close_end);
     return(result);
    }
   }
   if(!token_it_dec_non_whitespace(&it)){ return {}; }
   prev = token_it_read(&it);
   if(prev == 0){ return {}; }
  }
 }
 if(member_complete_is_identifier(prev)){
  result.alias = push_token_lexeme(app, arena, buffer, prev);
 }
 return(result);
}

function Member_Complete_Struct member_complete_struct_fields(Application_Links *app, Arena *arena, Buffer_ID buffer, Range_i64 body);

function b32
member_complete_resolve_struct(Application_Links *app, Arena *arena, String_Const_u8 type, Member_Complete_Struct *out, i32 base_depth){
 for(i32 depth = 0; depth < MEMBER_COMPLETE_TYPEDEF_DEPTH && type.size > 0; depth += 1){
  // collect candidate notes under the lock, inspect tokens after
  Member_Complete_Note_Ref candidates[16];
  i32 candidate_count = member_complete_find_notes(app, CodeIndexNote_Type, type, candidates, ArrayCount(candidates));

  String_Const_u8 alias = {};
  for(i32 i = 0; i < candidate_count; i += 1){
   Token_Array tokens = get_token_array_from_buffer(app, candidates[i].buffer);
   if(tokens.tokens == 0){ continue; }
   Member_Complete_Body body = member_complete_body_at_note(app, arena, candidates[i].buffer, &tokens, candidates[i].pos);
   if(body.buffer != 0){
    *out = member_complete_struct_fields(app, arena, body.buffer, body.range);
    // own fields first, then the base classes' (struct_fields leaves room up to MAX_FIELDS)
    if(base_depth < MEMBER_COMPLETE_BASE_DEPTH){
     for(i32 k = 0; k < body.base_count; k += 1){
      if(string_match(body.bases[k], type)){ continue; }
      Member_Complete_Struct base = {};
      if(!member_complete_resolve_struct(app, arena, body.bases[k], &base, base_depth + 1)){ continue; }
      for(i32 f = 0; f < base.count && out->count < MEMBER_COMPLETE_MAX_FIELDS; f += 1){
       out->fields[out->count++] = base.fields[f];
      }
     }
    }
    return(true);
   }
   if(alias.size == 0 && body.alias.size > 0 && !string_match(body.alias, type)){ alias = body.alias; }
  }
  type = alias;
 }
 return(false);
}

//- 4. fields

function Member_Complete_Struct
member_complete_struct_fields(Application_Links *app, Arena *arena, Buffer_ID buffer, Range_i64 body){
 Member_Complete_Struct result = {};
 Token_Array tokens = get_token_array_from_buffer(app, buffer);
 if(tokens.tokens == 0){ return(result); }

 // the tokens strictly inside the braces, without whitespace and comments
 i64 first = token_index_from_pos(&tokens, body.min);
 i64 last  = token_index_from_pos(&tokens, body.max - 1);
 Scratch_Block scratch(app, arena);
 Token **v = push_array(scratch, Token*, Max(1, last - first));
 i32 n = 0;
 for(i64 i = first + 1; i < last; i += 1){
  Token *token = tokens.tokens + i;
  if(token->kind == TokenBaseKind_Whitespace || token->kind == TokenBaseKind_Comment){ continue; }
  v[n++] = token;
 }

 result.fields = push_array(arena, Member_Complete_Field, MEMBER_COMPLETE_MAX_FIELDS);
 String_Const_u8 last_type = {};
 i32 paren = 0;
 for(i32 i = 0; i < n && result.count < MEMBER_COMPLETE_MAX_FIELDS; i += 1){
  Token *token = v[i];
  switch(token->sub_kind){
   case TokenCppKind_BraceOp:{
    // anonymous struct/union members are reachable directly; skip any other block
    // (method bodies, nested named types, enums, initializers)
    b32 anonymous = (i > 0 && (v[i-1]->sub_kind == TokenCppKind_Struct || v[i-1]->sub_kind == TokenCppKind_Union));
    if(!anonymous){
     for(i32 nest = 0; i < n; i += 1){
      if(v[i]->sub_kind == TokenCppKind_BraceOp){ nest += 1; }
      if(v[i]->sub_kind == TokenCppKind_BraceCl){ nest -= 1; if(nest == 0){ break; } }
     }
    }
   }break;
   case TokenCppKind_ParenOp:   { paren += 1; }break;
   case TokenCppKind_ParenCl:   { paren -= 1; }break;
   case TokenCppKind_Semicolon: { last_type = {}; }break;
   case TokenCppKind_Eq:{
    // default initializer (`Foo x = bar;`, `int a = f(1, 2), b;`): skip to the `,` / `;`
    // that ends it, so identifiers inside aren't taken as fields
    if(paren != 0){ break; }
    for(i32 nest = 0; i + 1 < n; i += 1){
     i16 k = v[i+1]->sub_kind;
     if(nest == 0 && (k == TokenCppKind_Comma || k == TokenCppKind_Semicolon)){ break; }
     if(k == TokenCppKind_ParenOp || k == TokenCppKind_BraceOp || k == TokenCppKind_BrackOp){ nest += 1; }
     if(k == TokenCppKind_ParenCl || k == TokenCppKind_BraceCl || k == TokenCppKind_BrackCl){
      if(nest == 0){ break; }
      nest -= 1;
     }
    }
   }break;
   case TokenCppKind_Identifier:{
    if(paren != 0 || i + 1 >= n){ break; }
    switch(v[i+1]->sub_kind){
     case TokenCppKind_Semicolon: case TokenCppKind_Comma: case TokenCppKind_BrackOp:
     case TokenCppKind_Eq:        case TokenCppKind_Colon: break;
     default: continue;
    }
    i32 j = i - 1;
    while(j >= 0 && member_complete_is_declarator_noise(v[j])){ j -= 1; }
    String_Const_u8 type = {};
    if(j >= 0 && member_complete_is_identifier(v[j])){
     type = push_token_lexeme(app, arena, buffer, v[j]);
     last_type = type;
    }
    else if(j >= 0 && v[j]->sub_kind == TokenCppKind_Comma){
     type = last_type;
    }
    else{
     last_type = {};
    }
    Member_Complete_Field *field = result.fields + result.count++;
    field->name = push_token_lexeme(app, arena, buffer, token);
    field->type = type;
   }break;
  }
 }
 return(result);
}

//- Query

function Member_Complete
member_complete_query(Application_Links *app, Arena *arena, Buffer_ID buffer, i64 pos){
 Member_Complete result = {};
 Nasr_Language lang = nasr_buffer_language(app, buffer);
 if(lang != NasrLang_C && lang != NasrLang_Cpp && lang != NasrLang_CHeader){ return(result); }
 Token_Array tokens = get_token_array_from_buffer(app, buffer);
 if(tokens.tokens == 0){ return(result); }

 Range_i64 needle = Ii64(pos);
 for(i32 i = 0; i < MEMBER_COMPLETE_MAX_NEEDLE && needle.min > 0; i += 1){
  u8 c = buffer_get_char(app, buffer, needle.min - 1);
  if(!(character_is_alpha_numeric(c) || c == '_')){ break; }
  needle.min -= 1;
 }
 // NOTE(nasr): the replace range also covers the rest of the identifier after the cursor
 // (`a.fo|o`), matching still only uses what's before the cursor
 i64 buffer_size = buffer_get_size(app, buffer);
 for(i32 i = 0; i < MEMBER_COMPLETE_MAX_NEEDLE && needle.max < buffer_size; i += 1){
  u8 c = buffer_get_char(app, buffer, needle.max);
  if(!(character_is_alpha_numeric(c) || c == '_')){ break; }
  needle.max += 1;
 }

 Scratch_Block scratch(app, arena);
 Member_Complete_Root root = {};
 String_Const_u8 chain[MEMBER_COMPLETE_MAX_CHAIN];
 i32 chain_count = 0;
 if(!member_complete_parse_chain(app, scratch, buffer, &tokens, needle.min, &root, chain, &chain_count)){ return(result); }

 Member_Complete_Struct s = {};
 if(!member_complete_resolve_root(app, scratch, buffer, &tokens, root, &s)){ return(result); }
 for(i32 k = 0; k < chain_count; k += 1){
  String_Const_u8 field_type = {};
  for(i32 i = 0; i < s.count; i += 1){
   if(string_match(s.fields[i].name, chain[k])){ field_type = s.fields[i].type; break; }
  }
  if(!member_complete_resolve_struct(app, scratch, field_type, &s)){ return(result); }
 }

 result.resolved = true;
 result.needle = needle;
 String_Const_u8 typed = push_buffer_range(app, scratch, buffer, Ii64(needle.min, pos));
 result.matches = push_array(arena, String_Const_u8, Max(1, s.count));
 // NOTE(nasr): two passes: exact-case prefix matches first, then the case-insensitive rest
 for(i32 pass = 0; pass < 2; pass += 1){
  for(i32 i = 0; i < s.count; i += 1){
   String_Const_u8 name = s.fields[i].name;
   if(name.size < typed.size){ continue; }
   String_Const_u8 prefix = string_prefix(name, typed.size);
   b32 exact = string_match(prefix, typed);
   if(pass == 0 ? exact : (!exact && string_match_insensitive(prefix, typed))){
    result.matches[result.match_count++] = push_string_copy(arena, name);
   }
  }
 }
 return(result);
}

//- Tab command

CUSTOM_COMMAND_SIG(nasr_complete)
CUSTOM_DOC("Completes struct members after `.` or `->` when the type resolves, otherwise falls back to word_complete. Repeat to cycle.")
{
 View_ID view = get_active_view(app, Access_ReadWriteVisible);
 Buffer_ID buffer = view_get_buffer(app, view, Access_ReadWriteVisible);
 if(buffer == 0){ return; }

 struct Cycle{
  b32 active;
  Buffer_ID buffer;
  Range_i64 range;            // the text currently standing in for the completion
  String_Const_u8 typed;      // what was typed before cycling started
  String_Const_u8 *matches;
  i32 count;
  i32 index;
 };
 local_persist Arena arena = make_arena_system();
 local_persist Cycle cycle = {};

 Managed_Scope scope = view_get_managed_scope(app, view);
 Rewrite_Type *rewrite = scope_attachment(app, scope, view_rewrite_loc, Rewrite_Type);
 i64 pos = view_get_cursor_pos(app, view);
 b32 continuing = (cycle.active && rewrite != 0 && *rewrite == Rewrite_WordComplete &&
                   cycle.buffer == buffer && cycle.range.max == pos);
 if(!continuing){
  cycle = {};
  linalloc_clear(&arena);
  Member_Complete mc = member_complete_query(app, &arena, buffer, pos);
  if(!mc.resolved){
   word_complete(app);
   return;
  }
  if(mc.match_count == 0){ return; }
  cycle.active = true;
  cycle.buffer = buffer;
  cycle.range = mc.needle;
  cycle.typed = push_buffer_range(app, &arena, buffer, mc.needle);
  cycle.matches = mc.matches;
  cycle.count = mc.match_count;
  cycle.index = -1;
 }

 // cycle through the matches, then back to what was typed
 cycle.index = (cycle.index + 1) % (cycle.count + 1);
 String_Const_u8 str = (cycle.index == cycle.count ? cycle.typed : cycle.matches[cycle.index]);
 buffer_replace_range(app, buffer, cycle.range, str);
 cycle.range.max = cycle.range.min + str.size;
 view_set_cursor_and_preferred_x(app, view, seek_pos(cycle.range.max));
 set_next_rewrite(app, view, Rewrite_WordComplete);
}
