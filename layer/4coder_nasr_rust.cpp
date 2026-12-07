// NOTE(nasr): Rust support.
//
// - nasr_lex_rust / nasr_lex_rust_breaks: a hand-written lexer, same approach as the Odin one.
//   Tokens reuse the C++ sub-kinds (BraceOp, Eq, ColonColon, ...) so indentation, scope matching,
//   vim motions and the layer's token coloring work unchanged. Primitives / control flow use the
//   byp kinds; struct/enum/union/trait/type/impl/fn use byp_TokenKind_TypeKeyword (struct color,
//   no "};" auto-insert).
//   Handles: nested `/* */` comments, `#!` shebangs (buffer start only, not `#![`), raw strings
//   with any number of hashes (r"..", r#".."#, br#..#, cr#..#), byte / C strings (b"..", c".."),
//   multi-line "..." strings with escapes, char literals vs lifetimes / labels ('a' vs 'a),
//   byte chars (b'x'), raw identifiers (r#type), 0x/0o/0b numbers, `_` separators, type suffixes
//   (1u8, 0xffu32, 1e5f32), and `1..2` / `x.0` staying a range / field access instead of a float.
//   `#` / `#!` of an attribute is a preprocessor token; its `[ ... ]` lexes normally so brackets
//   still nest. An identifier followed by `!` (not `!=`) is flagged nasr_TokenFlag_MacroCall.
// - nasr_rust_index: runs after the generic (non-C++) code index parse and adds notes:
//     fn name                                  Function
//     struct|enum|union|trait|type Name        Type   (enum variants become Enum notes)
//     const NAME / static [mut] NAME           Global
//     macro_rules! name                        Macro
//
// Dispatch is in 4coder_nasr_language.cpp (nasr_buffer_lexer and friends).

struct Nasr_Rust_Keyword{
 String_Const_u8 str;
 Token_Base_Kind kind;
 i16 sub_kind;
};

global Nasr_Rust_Keyword nasr_rust_keywords[] = {
 // control flow
 {str8_lit("if"),          byp_TokenKind_ControlFlow, TokenCppKind_If},
 {str8_lit("else"),        byp_TokenKind_ControlFlow, TokenCppKind_Else},
 {str8_lit("match"),       byp_TokenKind_ControlFlow, TokenCppKind_Switch},
 {str8_lit("loop"),        byp_TokenKind_ControlFlow, TokenCppKind_While},
 {str8_lit("while"),       byp_TokenKind_ControlFlow, TokenCppKind_While},
 {str8_lit("for"),         byp_TokenKind_ControlFlow, TokenCppKind_For},
 {str8_lit("in"),          byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("break"),       byp_TokenKind_ControlFlow, TokenCppKind_Break},
 {str8_lit("continue"),    byp_TokenKind_ControlFlow, TokenCppKind_Continue},
 {str8_lit("return"),      byp_TokenKind_ControlFlow, TokenCppKind_Return},
 {str8_lit("yield"),       byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("await"),       byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},

 // item keywords
 {str8_lit("struct"),      byp_TokenKind_TypeKeyword, TokenCppKind_Struct},
 {str8_lit("enum"),        byp_TokenKind_TypeKeyword, TokenCppKind_Enum},
 {str8_lit("union"),       byp_TokenKind_TypeKeyword, TokenCppKind_Union},
 {str8_lit("trait"),       byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("type"),        byp_TokenKind_TypeKeyword, TokenCppKind_Typedef},
 {str8_lit("impl"),        byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("fn"),          byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},

 // other keywords
 {str8_lit("let"),         TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("mut"),         TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("const"),       TokenBaseKind_Keyword, TokenCppKind_Const},
 {str8_lit("static"),      TokenBaseKind_Keyword, TokenCppKind_Static},
 {str8_lit("pub"),         TokenBaseKind_Keyword, TokenCppKind_Public},
 {str8_lit("crate"),       TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("super"),       TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("self"),        TokenBaseKind_Keyword, TokenCppKind_This},
 {str8_lit("Self"),        TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("use"),         TokenBaseKind_Keyword, TokenCppKind_Using},
 {str8_lit("mod"),         TokenBaseKind_Keyword, TokenCppKind_Namespace},
 {str8_lit("as"),          TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("where"),       TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("unsafe"),      TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("extern"),      TokenBaseKind_Keyword, TokenCppKind_Extern},
 {str8_lit("ref"),         TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("move"),        TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("dyn"),         TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("async"),       TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("macro_rules"), TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},

 // literals
 {str8_lit("true"),        TokenBaseKind_LiteralInteger, TokenCppKind_LiteralTrue},
 {str8_lit("false"),       TokenBaseKind_LiteralInteger, TokenCppKind_LiteralFalse},

 // primitive types
 {str8_lit("bool"),        byp_TokenKind_Primitive, TokenCppKind_Bool},
 {str8_lit("char"),        byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("str"),         byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("i8"),          byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i16"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i32"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i64"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i128"),        byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("isize"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u8"),          byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u16"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u32"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u64"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u128"),        byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("usize"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("f32"),         byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("f64"),         byp_TokenKind_Primitive, TokenCppKind_Double},
};

// NOTE(nasr): lookup tables for the hot paths, built on first use. Classes are ASCII only; bytes
// >= 0x80 take the UTF-8 path. Keywords are found through a small open-addressing hash of
// (length, first byte, last byte) instead of a scan of the whole table per identifier.
enum{
 NasrRustClass_Space      = 1,
 NasrRustClass_IdentStart = 2,
 NasrRustClass_Ident      = 4,
};
#define NASR_RUST_KW_SLOTS 256
global u8 nasr_rust_class[256];
global u8 nasr_rust_kw_slot[NASR_RUST_KW_SLOTS]; // keyword index + 1, 0 = empty
global b32 nasr_rust_tables_ready;

function u32
nasr_rust_kw_hash(u8 *str, u64 size){
 return((u32)(size*31 + str[0]*7 + str[size - 1]*3) & (NASR_RUST_KW_SLOTS - 1));
}

function void
nasr_rust_build_tables(void){
 for (i32 c = 0; c < 128; c += 1){
  u8 bits = 0;
  if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v'){ bits |= NasrRustClass_Space; }
  if (character_is_alpha((u8)c)){ bits |= NasrRustClass_IdentStart|NasrRustClass_Ident; }
  if ('0' <= c && c <= '9'){ bits |= NasrRustClass_Ident; }
  nasr_rust_class[c] = bits;
 }
 for (i32 k = 0; k < ArrayCount(nasr_rust_keywords); k += 1){
  String_Const_u8 kw = nasr_rust_keywords[k].str;
  u32 h = nasr_rust_kw_hash(kw.str, kw.size);
  while (nasr_rust_kw_slot[h] != 0){ h = (h + 1) & (NASR_RUST_KW_SLOTS - 1); }
  nasr_rust_kw_slot[h] = (u8)(k + 1);
 }
 nasr_rust_tables_ready = true;
}

// returns the keyword entry for an identifier, or 0
function Nasr_Rust_Keyword*
nasr_rust_keyword_lookup(u8 *str, u64 size){
 // all Rust keywords and primitive names are ASCII of length 2..11
 if (size < 2 || size > 11){ return(0); }
 for (u32 h = nasr_rust_kw_hash(str, size);; h = (h + 1) & (NASR_RUST_KW_SLOTS - 1)){
  u8 slot = nasr_rust_kw_slot[h];
  if (slot == 0){ return(0); }
  Nasr_Rust_Keyword *kw = nasr_rust_keywords + (slot - 1);
  if (kw->str.size == size && block_match(kw->str.str, str, size)){ return(kw); }
 }
}

function void
nasr_lex_rust_init(Text_Lex_State *state, String_Const_u8 text, b32 at_buffer_start){
 if (!nasr_rust_tables_ready){ nasr_rust_build_tables(); }
 block_zero_struct(state);
 state->s = text.str;
 state->n = (i64)text.size;
 state->at_buffer_start = at_buffer_start;
}

// NOTE(nasr): s[i] is just past the opening `r` / `br` / `cr`: count `#`s, expect `"`. Returns the
// hash count, or -1 when this isn't a raw string (`r#ident` raw identifier, plain `r`).
function i32
nasr_rust_raw_string_hashes(u8 *s, i64 i, i64 n){
 i32 hashes = 0;
 for (; i < n && s[i] == '#'; i += 1){ hashes += 1; }
 return((i < n && s[i] == '"') ? hashes : -1);
}

// NOTE(nasr): s[i] is the opening `"` of a raw string with `hashes` hashes; returns one past its end
function i64
nasr_rust_skip_raw_string(u8 *s, i64 i, i64 n, i32 hashes){
 i += 1;
 for (; i < n; i += 1){
  if (s[i] != '"'){ continue; }
  i32 k = 0;
  for (; k < hashes && i + 1 + k < n && s[i + 1 + k] == '#'; k += 1);
  if (k == hashes){ return(i + 1 + hashes); }
 }
 return(n);
}

// NOTE(nasr): s[i] is the opening `"`; escapes skip the next byte (so `\"` and `\<newline>` work)
function i64
nasr_rust_skip_string(u8 *s, i64 i, i64 n){
 i += 1;
 while (i < n){
  if (s[i] == '\\'){ i += 2; continue; }
  if (s[i] == '"'){ return(i + 1); }
  i += 1;
 }
 return(n);
}

// NOTE(nasr): s[i] is the opening `'`. A char literal is one char or escape then `'`; anything else
// starting with an identifier is a lifetime / label. Sets *is_char, returns one past the token.
function i64
nasr_rust_skip_quote(u8 *s, i64 i, i64 n, b32 *is_char){
 *is_char = false;
 i64 j = i + 1;
 if (j >= n){ return(j); }
 if (s[j] == '\\'){
  j += 1;
  if (j < n && s[j] == 'u' && j + 1 < n && s[j + 1] == '{'){
   for (j += 2; j < n && s[j] != '}' && s[j] != '\'' && s[j] != '\n'; j += 1);
   if (j < n && s[j] == '}'){ j += 1; }
  }
  else if (j < n && s[j] == 'x'){
   j += 1;
   for (i32 d = 0; d < 2 && j < n && lex_is_hex(s[j]); d += 1){ j += 1; }
  }
  else if (j < n && s[j] != '\n'){
   j += 1;
  }
  *is_char = true;
  if (j < n && s[j] == '\''){ j += 1; }
  return(j);
 }
 i32 len = 1;
 lex_utf8_decode(s, j, n, &len);
 if (j + len < n && s[j + len] == '\''){
  *is_char = true;
  return(j + len + 1);
 }
 // lifetime / label: 'a, 'static, '_
 i32 id_len = 0;
 if (lex_is_ident_start_at(s, j, n, &id_len)){
  j += id_len;
  while (lex_is_ident_at(s, j, n, &id_len)){ j += id_len; }
  return(j);
 }
 return(i + 1);
}

function b32
nasr_lex_rust_breaks(Arena *arena, Token_List *list, Text_Lex_State *state, u64 max){
 u8 *s = state->s;
 i64 n = state->n;
 i64 i = state->i;
 u64 emitted = 0;

 // UTF-8 BOM at the start of the buffer, emitted as whitespace so token coverage stays contiguous
 if (!state->started){
  state->started = true;
  if (state->at_buffer_start && i == 0 && n >= 3 && s[0] == 0xEF && s[1] == 0xBB && s[2] == 0xBF){
   Token bom = {};
   bom.pos = 0;
   bom.size = 3;
   bom.kind = TokenBaseKind_Whitespace;
   bom.sub_kind = TokenCppKind_Whitespace;
   token_list_push(arena, list, &bom);
   i = 3;
   state->shebang_pos = 3;
   emitted += 1;
  }
 }

#define NasrRustAt(k) ((i + (k)) < n ? s[i + (k)] : 0)
 while (i < n && emitted < max){
  i64 start = i;
  u8 c = s[i];
  Token token = {};
  token.pos = start;
  token.kind = TokenBaseKind_LexError;
  token.sub_kind = TokenCppKind_LexError;

  if (nasr_rust_class[c] & NasrRustClass_Space){
   for (i += 1; i < n && (nasr_rust_class[s[i]] & NasrRustClass_Space); i += 1);
   token.kind = TokenBaseKind_Whitespace;
   token.sub_kind = TokenCppKind_Whitespace;
  }
  else if (c == '/' && NasrRustAt(1) == '/'){
   for (; i < n && s[i] != '\n'; i += 1);
   token.kind = TokenBaseKind_Comment;
   token.sub_kind = TokenCppKind_LineComment;
  }
  else if (c == '/' && NasrRustAt(1) == '*'){
   // Rust block comments nest.
   i += 2;
   i32 depth = 1;
   while (i < n && depth > 0){
    if (s[i] == '/' && NasrRustAt(1) == '*'){ depth += 1; i += 2; }
    else if (s[i] == '*' && NasrRustAt(1) == '/'){ depth -= 1; i += 2; }
    else{ i += 1; }
   }
   token.kind = TokenBaseKind_Comment;
   token.sub_kind = TokenCppKind_BlockComment;
  }
  else if (c == '#'){
   if (state->at_buffer_start && start == state->shebang_pos && NasrRustAt(1) == '!' && NasrRustAt(2) != '['){
    for (; i < n && s[i] != '\n'; i += 1);
    token.kind = TokenBaseKind_Comment;
    token.sub_kind = TokenCppKind_LineComment;
   }
   else{
    // attribute `#[` / `#![`: only the `#` / `#!` here, the brackets lex normally
    i += (NasrRustAt(1) == '!' && NasrRustAt(2) == '[') ? 2 : 1;
    token.kind = TokenBaseKind_Preprocessor;
    token.sub_kind = TokenCppKind_PPUnknown;
   }
  }
  else if (c == '"'){
   i = nasr_rust_skip_string(s, i, n);
   token.kind = TokenBaseKind_LiteralString;
   token.sub_kind = TokenCppKind_LiteralString;
  }
  else if (c == '\''){
   b32 is_char = false;
   i = nasr_rust_skip_quote(s, i, n, &is_char);
   if (is_char){
    token.kind = TokenBaseKind_LiteralString;
    token.sub_kind = TokenCppKind_LiteralCharacter;
   }
   else if (i - start > 1){
    token.kind = TokenBaseKind_Keyword; // lifetime / label
    token.sub_kind = TokenCppKind_KeywordGeneric;
   }
  }
  else if (lex_is_digit(c)){
   u8 p = (c == '0') ? NasrRustAt(1) : 0;
   b32 is_float = false;
   b32 is_hex = false;
   if (p == 'x' || p == 'o' || p == 'b'){
    is_hex = (p == 'x');
    i += 2;
    for (; i < n; i += 1){
     u8 d = s[i];
     b32 ok = (d == '_' ||
               (p == 'x' && lex_is_hex(d)) ||
               (p == 'o' && lex_is_octal(d)) ||
               (p == 'b' && lex_is_binary(d)));
     if (!ok){ break; }
    }
   }
   else{
    for (; i < n && (lex_is_digit(s[i]) || s[i] == '_'); i += 1);
    // `1.5` / `1.` are floats; `1..2` is a range and `1.max(2)` / `x.0.1` are field/method access
    if (i < n && s[i] == '.' && NasrRustAt(1) != '.'){
     i32 id_len = 0;
     if (!lex_is_ident_start_at(s, i + 1, n, &id_len)){
      is_float = true;
      i += 1;
      for (; i < n && (lex_is_digit(s[i]) || s[i] == '_'); i += 1);
     }
    }
    if (i < n && (s[i] == 'e' || s[i] == 'E')){
     i64 k = i + 1;
     if (k < n && (s[k] == '+' || s[k] == '-')){ k += 1; }
     for (; k < n && s[k] == '_'; k += 1);
     if (k < n && lex_is_digit(s[k])){
      is_float = true;
      i = k;
      for (; i < n && (lex_is_digit(s[i]) || s[i] == '_'); i += 1);
     }
    }
   }
   // type suffix: 1u8, 0xffu32, 2.5f32, 1e5f64
   if (i < n && character_is_alpha(s[i])){
    if (s[i] == 'f'){ is_float = true; }
    for (; i < n && lex_is_ascii_ident(s[i]); i += 1);
   }
   token.kind = is_float ? TokenBaseKind_LiteralFloat : TokenBaseKind_LiteralInteger;
   token.sub_kind = is_float ? TokenCppKind_LiteralFloat64 : (is_hex ? TokenCppKind_LiteralIntegerHex : TokenCppKind_LiteralInteger);
  }
  else{
   // string / char prefixes: r".." r#".."# b".." b'x' br#".."# c".." cr#".."#, raw ident r#name
   b32 handled = false;
   if (c == 'b' || c == 'c' || c == 'r'){
    i64 after = i + 1;
    b32 raw = (c == 'r');
    if ((c == 'b' || c == 'c') && NasrRustAt(1) == 'r'){ raw = true; after = i + 2; }
    if (raw){
     i32 hashes = nasr_rust_raw_string_hashes(s, after, n);
     if (hashes >= 0){
      i = nasr_rust_skip_raw_string(s, after + hashes, n, hashes);
      token.kind = TokenBaseKind_LiteralString;
      token.sub_kind = TokenCppKind_LiteralStringRaw;
      handled = true;
     }
     else if (c == 'r' && NasrRustAt(1) == '#'){
      i32 id_len = 0;
      if (lex_is_ident_start_at(s, i + 2, n, &id_len)){
       i += 2 + id_len;
       while (lex_is_ident_at(s, i, n, &id_len)){ i += id_len; }
       token.kind = TokenBaseKind_Identifier;
       token.sub_kind = TokenCppKind_Identifier;
       handled = true;
      }
     }
    }
    else if (NasrRustAt(1) == '"'){
     i = nasr_rust_skip_string(s, i + 1, n);
     token.kind = TokenBaseKind_LiteralString;
     token.sub_kind = TokenCppKind_LiteralString;
     handled = true;
    }
    else if (c == 'b' && NasrRustAt(1) == '\''){
     b32 is_char = false;
     i64 end = nasr_rust_skip_quote(s, i + 1, n, &is_char);
     if (is_char){
      i = end;
      token.kind = TokenBaseKind_LiteralString;
      token.sub_kind = TokenCppKind_LiteralCharacter;
      handled = true;
     }
    }
   }

   i32 id_len = 0;
   if (handled){
   }
   else if ((nasr_rust_class[c] & NasrRustClass_IdentStart) ||
            (c >= 0x80 && lex_is_ident_start_at(s, i, n, &id_len))){
    i += (c < 0x80) ? 1 : id_len;
    for (;;){
     for (; i < n && (nasr_rust_class[s[i]] & NasrRustClass_Ident); i += 1);
     if (i < n && s[i] >= 0x80 && lex_is_ident_at(s, i, n, &id_len)){ i += id_len; continue; }
     break;
    }
    token.kind = TokenBaseKind_Identifier;
    token.sub_kind = TokenCppKind_Identifier;
    Nasr_Rust_Keyword *kw = nasr_rust_keyword_lookup(s + start, (u64)(i - start));
    if (kw != 0){
     token.kind = kw->kind;
     token.sub_kind = kw->sub_kind;
    }
    if (token.kind == TokenBaseKind_Identifier && i < n && s[i] == '!' && NasrRustAt(1) != '='){
     token.flags |= nasr_TokenFlag_MacroCall;
    }
   }
   else{
    switch (c){
     case '{': i += 1; token.kind = TokenBaseKind_ScopeOpen;          token.sub_kind = TokenCppKind_BraceOp; break;
     case '}': i += 1; token.kind = TokenBaseKind_ScopeClose;         token.sub_kind = TokenCppKind_BraceCl; break;
     case '(': i += 1; token.kind = TokenBaseKind_ParentheticalOpen;  token.sub_kind = TokenCppKind_ParenOp; break;
     case ')': i += 1; token.kind = TokenBaseKind_ParentheticalClose; token.sub_kind = TokenCppKind_ParenCl; break;
     case '[': i += 1; token.kind = TokenBaseKind_ParentheticalOpen;  token.sub_kind = TokenCppKind_BrackOp; break;
     case ']': i += 1; token.kind = TokenBaseKind_ParentheticalClose; token.sub_kind = TokenCppKind_BrackCl; break;
     case ';': i += 1; token.kind = TokenBaseKind_StatementClose;     token.sub_kind = TokenCppKind_Semicolon; break;
     case ',': i += 1; token.kind = TokenBaseKind_StatementClose;     token.sub_kind = TokenCppKind_Comma; break;
     case '?': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_Ternary; break;
     case '~': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_Tilde; break;
     case '$': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_KeywordGeneric; break;
     case '@': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_KeywordGeneric; break;
     case ':':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == ':'){ i += 2; token.sub_kind = TokenCppKind_ColonColon; }
      else{ i += 1; token.sub_kind = TokenCppKind_Colon; }
     }break;
     case '=':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_EqEq; }
      else if (NasrRustAt(1) == '>'){ i += 2; token.sub_kind = TokenCppKind_Arrow; }
      else{ i += 1; token.sub_kind = TokenCppKind_Eq; }
     }break;
     case '!':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_NotEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Not; }
     }break;
     case '+':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_PlusEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Plus; }
     }break;
     case '-':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '>'){ i += 2; token.sub_kind = TokenCppKind_Arrow; }
      else if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_MinusEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Minus; }
     }break;
     case '*':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_StarEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Star; }
     }break;
     case '/':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_DivEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Div; }
     }break;
     case '%':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_ModEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Mod; }
     }break;
     case '^':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else{ i += 1; token.sub_kind = TokenCppKind_Xor; }
     }break;
     case '&':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '&'){ i += 2; token.sub_kind = TokenCppKind_AndAnd; }
      else if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else{ i += 1; token.sub_kind = TokenCppKind_And; }
     }break;
     case '|':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '|'){ i += 2; token.sub_kind = TokenCppKind_OrOr; }
      else if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else{ i += 1; token.sub_kind = TokenCppKind_Or; }
     }break;
     case '<':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '<' && NasrRustAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_LeftLeftEq; }
      else if (NasrRustAt(1) == '<'){ i += 2; token.sub_kind = TokenCppKind_LeftLeft; }
      else if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_LessEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Less; }
     }break;
     case '>':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '>' && NasrRustAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_RightRightEq; }
      else if (NasrRustAt(1) == '>'){ i += 2; token.sub_kind = TokenCppKind_RightRight; }
      else if (NasrRustAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_GrtrEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Grtr; }
     }break;
     case '.':{
      token.kind = TokenBaseKind_Operator;
      if (NasrRustAt(1) == '.' && (NasrRustAt(2) == '=' || NasrRustAt(2) == '.')){
       i += 3; token.sub_kind = TokenCppKind_DotDotDot;
      }
      else if (NasrRustAt(1) == '.'){ i += 2; token.sub_kind = TokenCppKind_DotDotDot; }
      else{ i += 1; token.sub_kind = TokenCppKind_Dot; }
     }break;
     default:{
      // Unknown byte or non-identifier Unicode codepoint -> LexError token
      i32 err_len = 1;
      if (c >= 0x80){ lex_utf8_decode(s, i, n, &err_len); }
      i += err_len;
     }break;
    }
   }
  }

  token.size = i - start;
  token_list_push(arena, list, &token);
  emitted += 1;
 }
#undef NasrRustAt

 state->i = i;
 if (i >= n){
  if (!state->emitted_eof){
   Token eof = {};
   eof.pos = n;
   eof.size = 0;
   eof.kind = TokenBaseKind_EOF;
   eof.sub_kind = TokenCppKind_EOF;
   token_list_push(arena, list, &eof);
   state->emitted_eof = true;
  }
  return(true);
 }
 return(false);
}

function Token_List
nasr_lex_rust(Arena *arena, String_Const_u8 text, b32 at_buffer_start){
 Token_List list = {};
 Text_Lex_State state = {};
 nasr_lex_rust_init(&state, text, at_buffer_start);
 nasr_lex_rust_breaks(arena, &list, &state, max_u64);
 return(list);
}

////////////////////////////////
// Code index

// NOTE(nasr): t[k] is `enum`: skip the name and generics up to `{`, then every identifier that
// starts a variant (after `{` or `,` at depth 0, past any `#[...]` attributes) is an Enum note
function void
nasr_rust_index_enum_variants(Code_Index_File *index, Generic_Parse_State *state, Token **t, i64 m, i64 k){
 for (; k < m && t[k]->kind != TokenBaseKind_ScopeOpen; k += 1){
  if (t[k]->kind == TokenBaseKind_StatementClose || t[k]->kind == TokenBaseKind_ScopeClose){ return; }
 }
 if (k >= m){ return; }
 k += 1;
 b32 expect_variant = true;
 i32 nest = 0;
 for (; k < m; k += 1){
  Token *token = t[k];
  if (token->kind == TokenBaseKind_ScopeOpen || token->kind == TokenBaseKind_ParentheticalOpen){ nest += 1; continue; }
  if (token->kind == TokenBaseKind_ParentheticalClose){ nest -= 1; continue; }
  if (token->kind == TokenBaseKind_ScopeClose){
   if (nest == 0){ break; }
   nest -= 1;
   continue;
  }
  if (nest > 0 || token->kind == TokenBaseKind_Preprocessor){ continue; }
  if (token->sub_kind == TokenCppKind_Comma){ expect_variant = true; continue; }
  if (expect_variant && token->kind == TokenBaseKind_Identifier){
   index_new_note(index, state, Ii64(token), CodeIndexNote_Enum, 0);
  }
  expect_variant = false;
 }
}

function void
nasr_rust_index(Code_Index_File *index, Generic_Parse_State *state){
 Token *tokens = state->it.tokens;
 i64 count = state->it.count;
 if (tokens == 0 || count == 0){ return; }

 // significant tokens only
 Token **t = push_array(state->arena, Token*, count);
 i64 m = 0;
 for (i64 k = 0; k < count; k += 1){
  Token *token = tokens + k;
  if (token->kind == TokenBaseKind_Whitespace || token->kind == TokenBaseKind_Comment ||
      token->kind == TokenBaseKind_EOF){
   continue;
  }
  t[m++] = token;
 }

 for (i64 k = 0; k + 1 < m; k += 1){
  Token *token = t[k];
  if (token->kind != byp_TokenKind_TypeKeyword && token->kind != TokenBaseKind_Keyword){ continue; }
  Token *next = t[k + 1];

  if (lex_token_matches(state, token, "fn")){
   if (next->kind == TokenBaseKind_Identifier){
    index_new_note(index, state, Ii64(next), CodeIndexNote_Function, 0);
   }
  }
  else if (lex_token_matches(state, token, "struct") || lex_token_matches(state, token, "union") ||
           lex_token_matches(state, token, "trait") || lex_token_matches(state, token, "type") ||
           lex_token_matches(state, token, "enum")){
   if (next->kind == TokenBaseKind_Identifier){
    index_new_note(index, state, Ii64(next), CodeIndexNote_Type, 0);
    if (lex_token_matches(state, token, "enum")){
     nasr_rust_index_enum_variants(index, state, t, m, k);
    }
   }
  }
  else if (lex_token_matches(state, token, "const") || lex_token_matches(state, token, "static")){
   // `const fn` is a function (handled at `fn`), `const _: () = ...` has no name
   i64 j = k + 1;
   if (j < m && lex_token_matches(state, t[j], "mut")){ j += 1; }
   if (j < m && t[j]->kind == TokenBaseKind_Identifier && !lex_token_matches(state, t[j], "_")){
    index_new_note(index, state, Ii64(t[j]), CodeIndexNote_Global, 0);
   }
  }
  else if (lex_token_matches(state, token, "macro_rules")){
   if (next->sub_kind == TokenCppKind_Not && k + 2 < m && t[k + 2]->kind == TokenBaseKind_Identifier){
    index_new_note(index, state, Ii64(t[k + 2]), CodeIndexNote_Macro, 0);
   }
  }
 }

 index->note_array = code_index_note_ptr_array_from_list(state->arena, &index->note_list);
}
