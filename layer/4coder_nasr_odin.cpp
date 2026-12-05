// NOTE(nasr): Odin support.
//
// - nasr_lex_odin / nasr_lex_odin_breaks: a hand-written lexer (no lexer generator step).
//   Tokens reuse the C++ sub-kinds (BraceOp, Eq, Comma, ...) so indentation, scope matching,
//   vim motions and the layer's token coloring work unchanged. Primitives / control flow use
//   the byp kinds; struct/union/enum/proc/... use byp_TokenKind_TypeKeyword (struct color,
//   but no "};" auto-insert like C's byp_TokenKind_Struct).
//   Matches core:odin/tokenizer on: UTF-8 BOM, `#!` shebangs (only at buffer start), `#+`
//   file tags, `#ident` directives and standalone `#`, nested `/* */` comments, raw backtick
//   strings, strict non-continuing `"..."` / `'...'` literals, base-validated `0b`/`0o`/`0d`/
//   `0z`/`0x`/`0h` (lower & upper case) numbers, decimal/hex-float `i`/`j`/`k` suffixes, and
//   two-colon `:` `:` tokenization.
// - nasr_odin_index: runs after the generic (non-C++) code index parse and adds notes for Odin
//   declarations, which drive function/type/enum/global coloring:
//     name :: proc ...                 Function   (also proc groups, #force_inline proc, spaced : :)
//     Name :: #type proc ...           Type       (also # type proc)
//     Name :: struct|union|enum|...    Type       (enum members become Enum notes)
//     Name :: distinct T / f32 / []T   Type
//     Name :: Other_Type / pkg.Type    Type       (same-file alias or Ada_Case type alias)
//     NAME :: value / X : T : v        Global     (untyped or typed constants, multi-name A, B :: ...)
//     name : T = v / name := v         Global     (file scope, including top-level when/foreign blocks)
//
// Dispatch (which lexer / indexer a buffer gets) is nasr_buffer_is_odin, used from the default
// hooks (full lex, incremental relex, code index tick).

struct Nasr_Odin_Keyword{
 String_Const_u8 str;
 Token_Base_Kind kind;
 i16 sub_kind;
};

global Nasr_Odin_Keyword nasr_odin_keywords[] = {
 // control flow
 {str8_lit("if"),          byp_TokenKind_ControlFlow, TokenCppKind_If},
 {str8_lit("else"),        byp_TokenKind_ControlFlow, TokenCppKind_Else},
 {str8_lit("for"),         byp_TokenKind_ControlFlow, TokenCppKind_For},
 {str8_lit("switch"),      byp_TokenKind_ControlFlow, TokenCppKind_Switch},
 {str8_lit("case"),        byp_TokenKind_ControlFlow, TokenCppKind_Case},
 {str8_lit("break"),       byp_TokenKind_ControlFlow, TokenCppKind_Break},
 {str8_lit("continue"),    byp_TokenKind_ControlFlow, TokenCppKind_Continue},
 {str8_lit("return"),      byp_TokenKind_ControlFlow, TokenCppKind_Return},
 {str8_lit("do"),          byp_TokenKind_ControlFlow, TokenCppKind_Do},
 {str8_lit("fallthrough"), byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("defer"),       byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("when"),        byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("in"),          byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("not_in"),      byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("or_else"),     byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("or_return"),   byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("or_break"),    byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},
 {str8_lit("or_continue"), byp_TokenKind_ControlFlow, TokenCppKind_KeywordGeneric},

 // type constructors
 {str8_lit("struct"),      byp_TokenKind_TypeKeyword, TokenCppKind_Struct},
 {str8_lit("union"),       byp_TokenKind_TypeKeyword, TokenCppKind_Union},
 {str8_lit("enum"),        byp_TokenKind_TypeKeyword, TokenCppKind_Enum},
 {str8_lit("proc"),        byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("bit_set"),     byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("bit_field"),   byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("map"),         byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("matrix"),      byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("dynamic"),     byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},
 {str8_lit("distinct"),    byp_TokenKind_TypeKeyword, TokenCppKind_KeywordGeneric},

 // other keywords
 {str8_lit("package"),     TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("import"),      TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("foreign"),     TokenBaseKind_Keyword, TokenCppKind_Extern},
 {str8_lit("using"),       TokenBaseKind_Keyword, TokenCppKind_Using},
 {str8_lit("cast"),        TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("transmute"),   TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("auto_cast"),   TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("context"),     TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("where"),       TokenBaseKind_Keyword, TokenCppKind_KeywordGeneric},
 {str8_lit("asm"),         TokenBaseKind_Keyword, TokenCppKind_Asm},

 // predeclared value constants (match C++ true/false/NULL base kind)
 {str8_lit("true"),        TokenBaseKind_LiteralInteger, TokenCppKind_LiteralTrue},
 {str8_lit("false"),       TokenBaseKind_LiteralInteger, TokenCppKind_LiteralFalse},
 {str8_lit("nil"),         TokenBaseKind_LiteralInteger, TokenCppKind_Null},

 // predeclared primitive types (and typeid keyword)
 {str8_lit("bool"),        byp_TokenKind_Primitive, TokenCppKind_Bool},
 {str8_lit("b8"),          byp_TokenKind_Primitive, TokenCppKind_Bool},
 {str8_lit("b16"),         byp_TokenKind_Primitive, TokenCppKind_Bool},
 {str8_lit("b32"),         byp_TokenKind_Primitive, TokenCppKind_Bool},
 {str8_lit("b64"),         byp_TokenKind_Primitive, TokenCppKind_Bool},
 {str8_lit("int"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("uint"),        byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i8"),          byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i16"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i32"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i64"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i128"),        byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u8"),          byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u16"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u32"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u64"),         byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u128"),        byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i16le"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i32le"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i64le"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i128le"),      byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u16le"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u32le"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u64le"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u128le"),      byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i16be"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i32be"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i64be"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("i128be"),      byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u16be"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u32be"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u64be"),       byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("u128be"),      byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("uintptr"),     byp_TokenKind_Primitive, TokenCppKind_Int},
 {str8_lit("byte"),        byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("rune"),        byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("f16"),         byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("f32"),         byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("f64"),         byp_TokenKind_Primitive, TokenCppKind_Double},
 {str8_lit("f16le"),       byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("f32le"),       byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("f64le"),       byp_TokenKind_Primitive, TokenCppKind_Double},
 {str8_lit("f16be"),       byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("f32be"),       byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("f64be"),       byp_TokenKind_Primitive, TokenCppKind_Double},
 {str8_lit("complex32"),     byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("complex64"),     byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("complex128"),    byp_TokenKind_Primitive, TokenCppKind_Double},
 {str8_lit("quaternion64"),  byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("quaternion128"), byp_TokenKind_Primitive, TokenCppKind_Float},
 {str8_lit("quaternion256"), byp_TokenKind_Primitive, TokenCppKind_Double},
 {str8_lit("string"),      byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("cstring"),     byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("string16"),    byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("cstring16"),   byp_TokenKind_Primitive, TokenCppKind_Char},
 {str8_lit("rawptr"),      byp_TokenKind_Primitive, TokenCppKind_Void},
 {str8_lit("typeid"),      byp_TokenKind_Primitive, TokenCppKind_Void},
 {str8_lit("any"),         byp_TokenKind_Primitive, TokenCppKind_Void},
};

function b32
nasr_odin_is_binary(u8 c){
 return(c == '0' || c == '1');
}

function b32
nasr_odin_is_octal(u8 c){
 return('0' <= c && c <= '7');
}

function b32
nasr_odin_is_digit(u8 c){
 return('0' <= c && c <= '9');
}

function b32
nasr_odin_is_dozenal(u8 c){
 return(nasr_odin_is_digit(c) || c == 'a' || c == 'b' || c == 'A' || c == 'B');
}

function b32
nasr_odin_is_hex(u8 c){
 return(nasr_odin_is_digit(c) || ('a' <= c && c <= 'f') || ('A' <= c && c <= 'F'));
}

function b32
nasr_odin_is_ascii_ident(u8 c){
 return(character_is_alpha(c) || nasr_odin_is_digit(c));
}

// Decode one UTF-8 codepoint starting at s[i]. Invalid sequences return 0xFFFD with length 1.
function u32
nasr_odin_utf8_decode(u8 *s, i64 i, i64 n, i32 *out_len){
 u8 b0 = s[i];
 if (b0 < 0x80){
  *out_len = 1;
  return(b0);
 }
 if ((b0 & 0xE0) == 0xC0 && i + 1 < n){
  u8 b1 = s[i + 1];
  if ((b1 & 0xC0) == 0x80){
   u32 cp = ((u32)(b0 & 0x1F) << 6) | (u32)(b1 & 0x3F);
   if (cp >= 0x80){
    *out_len = 2;
    return(cp);
   }
  }
 }
 else if ((b0 & 0xF0) == 0xE0 && i + 2 < n){
  u8 b1 = s[i + 1], b2 = s[i + 2];
  if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80){
   u32 cp = ((u32)(b0 & 0x0F) << 12) | ((u32)(b1 & 0x3F) << 6) | (u32)(b2 & 0x3F);
   if (cp >= 0x800 && !(cp >= 0xD800 && cp <= 0xDFFF)){
    *out_len = 3;
    return(cp);
   }
  }
 }
 else if ((b0 & 0xF8) == 0xF0 && i + 3 < n){
  u8 b1 = s[i + 1], b2 = s[i + 2], b3 = s[i + 3];
  if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80 && (b3 & 0xC0) == 0x80){
   u32 cp = ((u32)(b0 & 0x07) << 18) | ((u32)(b1 & 0x3F) << 12) |
            ((u32)(b2 & 0x3F) << 6)  | (u32)(b3 & 0x3F);
   if (cp >= 0x10000 && cp <= 0x10FFFF){
    *out_len = 4;
    return(cp);
   }
  }
 }
 *out_len = 1;
 return(0xFFFD);
}

// Unicode letter check for non-ASCII identifier characters (rejects BOM, NBSP, smart quotes,
// dashes, box drawing, emojis/symbols, and invalid UTF-8).
function b32
nasr_odin_is_unicode_letter(u32 cp){
 if (cp < 0x80){ return(character_is_alpha((u8)cp)); }
 if (cp >= 0x00C0 && cp <= 0x02FF){ return(cp != 0x00D7 && cp != 0x00F7); } // Latin-1..Spacing Modifiers
 if (cp >= 0x0370 && cp <= 0x1FFF){ return(cp != 0x037E); }                 // Greek, Cyrillic, Armenian, Hebrew, Arabic, Indic, etc.
 if (cp >= 0x3040 && cp <= 0x31FF){ return(true); }                         // Hiragana, Katakana, Bopomofo, Hangul Compat
 if (cp >= 0x3400 && cp <= 0x4DBF){ return(true); }                         // CJK Extension A
 if (cp >= 0x4E00 && cp <= 0x9FFF){ return(true); }                         // CJK Unified Ideographs
 if (cp >= 0xAC00 && cp <= 0xD7AF){ return(true); }                         // Hangul Syllables
 if (cp >= 0xF900 && cp <= 0xFAFF){ return(true); }                         // CJK Compatibility Ideographs
 return(false);
}

function b32
nasr_odin_is_unicode_ident_cont(u32 cp){
 if (cp < 0x80){ return(nasr_odin_is_ascii_ident((u8)cp)); }
 if (nasr_odin_is_unicode_letter(cp)){ return(true); }
 if (cp >= 0x0300 && cp <= 0x036F){ return(true); } // Combining Diacritical Marks
 return(false);
}

function b32
nasr_odin_is_ident_start_at(u8 *s, i64 i, i64 n, i32 *out_len){
 if (i >= n){ *out_len = 0; return(false); }
 if (s[i] < 0x80){
  *out_len = 1;
  return(character_is_alpha(s[i]));
 }
 u32 cp = nasr_odin_utf8_decode(s, i, n, out_len);
 return(nasr_odin_is_unicode_letter(cp));
}

function b32
nasr_odin_is_ident_at(u8 *s, i64 i, i64 n, i32 *out_len){
 if (i >= n){ *out_len = 0; return(false); }
 if (s[i] < 0x80){
  *out_len = 1;
  return(nasr_odin_is_ascii_ident(s[i]));
 }
 u32 cp = nasr_odin_utf8_decode(s, i, n, out_len);
 return(nasr_odin_is_unicode_ident_cont(cp));
}

function void
nasr_lex_odin_init(Nasr_Odin_Lex_State *state, String_Const_u8 text, b32 at_buffer_start){
 state->s = text.str;
 state->n = (i64)text.size;
 state->i = 0;
 state->shebang_pos = 0;
 state->at_buffer_start = at_buffer_start;
 state->started = false;
 state->emitted_eof = false;
}

function b32
nasr_lex_odin_breaks(Arena *arena, Token_List *list, Nasr_Odin_Lex_State *state, u64 max){
 u8 *s = state->s;
 i64 n = state->n;
 i64 i = state->i;
 u64 emitted = 0;

 // Skip a leading UTF-8 BOM at offset 0 of the buffer (emit as whitespace to keep byte coverage contiguous).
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

#define NasrOdinAt(k) ((i + (k)) < n ? s[i + (k)] : 0)
 while (i < n && emitted < max){
  i64 start = i;
  u8 c = s[i];
  Token token = {};
  token.pos = start;
  token.kind = TokenBaseKind_LexError;
  token.sub_kind = TokenCppKind_LexError;

  if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v'){
   for (; i < n && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n' || s[i] == '\f' || s[i] == '\v'); i += 1);
   token.kind = TokenBaseKind_Whitespace;
   token.sub_kind = TokenCppKind_Whitespace;
  }
  else if (c == '/' && NasrOdinAt(1) == '/'){
   for (; i < n && s[i] != '\n'; i += 1);
   token.kind = TokenBaseKind_Comment;
   token.sub_kind = TokenCppKind_LineComment;
  }
  else if (c == '/' && NasrOdinAt(1) == '*'){
   // Odin block comments nest.
   i += 2;
   i32 depth = 1;
   while (i < n && depth > 0){
    if (s[i] == '/' && NasrOdinAt(1) == '*'){ depth += 1; i += 2; }
    else if (s[i] == '*' && NasrOdinAt(1) == '/'){ depth -= 1; i += 2; }
    else{ i += 1; }
   }
   token.kind = TokenBaseKind_Comment;
   token.sub_kind = TokenCppKind_BlockComment;
  }
  else if (c == '#'){
   i32 id_len = 0;
   if (state->at_buffer_start && start == state->shebang_pos && NasrOdinAt(1) == '!'){
    for (; i < n && s[i] != '\n'; i += 1);
    token.kind = TokenBaseKind_Comment;
    token.sub_kind = TokenCppKind_LineComment;
   }
   else if (NasrOdinAt(1) == '+'){
    // File tag: #+build, #+vet, #+private, #+feature, ...
    for (; i < n && s[i] != '\n'; i += 1);
    token.kind = TokenBaseKind_Preprocessor;
    token.sub_kind = TokenCppKind_KeywordGeneric;
   }
   else if (nasr_odin_is_ident_start_at(s, i + 1, n, &id_len)){
    // Directive: #load, #partial, #force_inline, #type, #assert, ...
    i += 1 + id_len;
    while (nasr_odin_is_ident_at(s, i, n, &id_len)){ i += id_len; }
    token.kind = TokenBaseKind_Preprocessor;
    token.sub_kind = TokenCppKind_KeywordGeneric;
   }
   else{
    // Standalone '#' (e.g. `# partial` with whitespace)
    i += 1;
    token.kind = TokenBaseKind_Preprocessor;
    token.sub_kind = TokenCppKind_PPStringify;
   }
  }
  else if (c == '"'){
   i += 1;
   while (i < n && s[i] != '\n'){
    if (s[i] == '"'){ i += 1; break; }
    if (s[i] == '\\'){
     // Odin strings cannot escape newlines (no line continuation).
     if (i + 1 < n && s[i + 1] != '\n' && s[i + 1] != '\r'){
      i += 2;
     }
     else{
      i += 1;
     }
    }
    else{
     i += 1;
    }
   }
   token.kind = TokenBaseKind_LiteralString;
   token.sub_kind = TokenCppKind_LiteralString;
  }
  else if (c == '\''){
   i += 1;
   b32 closed = false;
   b32 valid = true;
   i32 rune_count = 0;
   while (i < n && s[i] != '\n'){
    if (s[i] == '\''){ i += 1; closed = true; break; }
    if (s[i] == '\\'){
     if (i + 1 >= n || s[i + 1] == '\n' || s[i + 1] == '\r'){
      valid = false;
      i += 1;
      break;
     }
     u8 esc = s[i + 1];
     i += 2;
     if (esc == 'x'){
      for (i32 d = 0; d < 2; d += 1){
       if (i < n && nasr_odin_is_hex(s[i])){ i += 1; }
       else{ valid = false; break; }
      }
     }
     else if (esc == 'u'){
      for (i32 d = 0; d < 4; d += 1){
       if (i < n && nasr_odin_is_hex(s[i])){ i += 1; }
       else{ valid = false; break; }
      }
     }
     else if (esc == 'U'){
      for (i32 d = 0; d < 8; d += 1){
       if (i < n && nasr_odin_is_hex(s[i])){ i += 1; }
       else{ valid = false; break; }
      }
     }
     else if (esc >= '0' && esc <= '7'){
      for (i32 d = 0; d < 2 && i < n && s[i] >= '0' && s[i] <= '7'; d += 1){ i += 1; }
     }
     else if (esc != 'a' && esc != 'b' && esc != 'e' && esc != 'f' &&
              esc != 'n' && esc != 'r' && esc != 't' && esc != 'v' &&
              esc != '\\' && esc != '\'' && esc != '"'){
      valid = false;
     }
     rune_count += 1;
    }
    else{
     i32 char_len = 1;
     u32 cp = nasr_odin_utf8_decode(s, i, n, &char_len);
     if (cp == 0xFFFD && char_len == 1 && s[i] >= 0x80){ valid = false; }
     i += char_len;
     rune_count += 1;
    }
   }
   if (valid && ((closed && rune_count == 1) || (!closed && rune_count <= 1))){
    token.kind = TokenBaseKind_LiteralString;
    token.sub_kind = TokenCppKind_LiteralCharacter;
   }
  }
  else if (c == '`'){
   // raw string, may span lines
   i += 1;
   for (; i < n && s[i] != '`'; i += 1);
   if (i < n){ i += 1; }
   token.kind = TokenBaseKind_LiteralString;
   token.sub_kind = TokenCppKind_LiteralStringRaw;
  }
  else if (nasr_odin_is_digit(c) || (c == '.' && nasr_odin_is_digit(NasrOdinAt(1)))){
   u8 p = (c == '0') ? NasrOdinAt(1) : 0;
   if (c == '0' && (p == 'b' || p == 'B' || p == 'o' || p == 'O' ||
                    p == 'd' || p == 'D' || p == 'z' || p == 'Z' ||
                    p == 'x' || p == 'X' || p == 'h' || p == 'H')){
    b32 is_hex_float = (p == 'h' || p == 'H');
    b32 is_dec_prefix = (p == 'd' || p == 'D');
    b32 has_digit = false;
    b32 valid = true;
    i += 2;
    for (; i < n; i += 1){
     u8 d = s[i];
     if (d == '_'){ continue; }
     b32 ok = false;
     switch (p){
      case 'b': case 'B': ok = nasr_odin_is_binary(d); break;
      case 'o': case 'O': ok = nasr_odin_is_octal(d); break;
      case 'd': case 'D': ok = nasr_odin_is_digit(d); break;
      case 'z': case 'Z': ok = nasr_odin_is_dozenal(d); break;
      default:            ok = nasr_odin_is_hex(d); break;
     }
     if (!ok){ break; }
     has_digit = true;
    }
    // Only hex floats (0h/0H) accept imaginary/quaternion suffixes among prefixed numbers.
    if (is_hex_float && has_digit && i < n && (s[i] == 'i' || s[i] == 'j' || s[i] == 'k')){
     i32 next_len = 0;
     if (!nasr_odin_is_ident_at(s, i + 1, n, &next_len)){
      i += 1;
     }
    }
    // Trailing invalid digits/letters (e.g. 0b102, 0o89, 0zcd, 0x10i) flag a lex error.
    if (i < n && nasr_odin_is_ascii_ident(s[i])){
     valid = false;
     for (; i < n && nasr_odin_is_ascii_ident(s[i]); i += 1);
    }
    if (has_digit && valid){
     if (is_hex_float){
      token.kind = TokenBaseKind_LiteralFloat;
      token.sub_kind = TokenCppKind_LiteralFloat64;
     }
     else{
      token.kind = TokenBaseKind_LiteralInteger;
      token.sub_kind = is_dec_prefix ? TokenCppKind_LiteralInteger : TokenCppKind_LiteralIntegerHex;
     }
    }
   }
   else{
    b32 is_float = false;
    for (; i < n && (nasr_odin_is_digit(s[i]) || s[i] == '_'); i += 1);
    // "1..<5" / "1..=5" / "1..5" is a range, not a float
    if (i < n && s[i] == '.' && NasrOdinAt(1) != '.'){
     is_float = true;
     i += 1;
     for (; i < n && (nasr_odin_is_digit(s[i]) || s[i] == '_'); i += 1);
    }
    if (i < n && (s[i] == 'e' || s[i] == 'E')){
     i64 k = i + 1;
     if (k < n && (s[k] == '+' || s[k] == '-')){ k += 1; }
     if (k < n && nasr_odin_is_digit(s[k])){
      is_float = true;
      i = k;
      for (; i < n && (nasr_odin_is_digit(s[i]) || s[i] == '_'); i += 1);
     }
    }
    // imaginary / quaternion suffix on decimal integer or float
    if (i < n && (s[i] == 'i' || s[i] == 'j' || s[i] == 'k')){
     i32 next_len = 0;
     if (!nasr_odin_is_ident_at(s, i + 1, n, &next_len)){
      is_float = true;
      i += 1;
     }
    }
    token.kind = is_float ? TokenBaseKind_LiteralFloat : TokenBaseKind_LiteralInteger;
    token.sub_kind = is_float ? TokenCppKind_LiteralFloat64 : TokenCppKind_LiteralInteger;
   }
  }
  else{
   i32 id_len = 0;
   if (nasr_odin_is_ident_start_at(s, i, n, &id_len)){
    i += id_len;
    while (nasr_odin_is_ident_at(s, i, n, &id_len)){ i += id_len; }
    String_Const_u8 lexeme = SCu8(s + start, i - start);
    token.kind = TokenBaseKind_Identifier;
    token.sub_kind = TokenCppKind_Identifier;
    // All Odin keywords and predeclared primitive names are lowercase ASCII of length 2..13.
    if (c >= 'a' && c <= 'z' && lexeme.size >= 2 && lexeme.size <= 13){
     for (i32 k = 0; k < ArrayCount(nasr_odin_keywords); k += 1){
      String_Const_u8 kw = nasr_odin_keywords[k].str;
      if (lexeme.size == kw.size && kw.str[0] == c && block_match(lexeme.str, kw.str, kw.size)){
       token.kind = nasr_odin_keywords[k].kind;
       token.sub_kind = nasr_odin_keywords[k].sub_kind;
       break;
      }
     }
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
     case ':': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_Colon; break;
     case '^': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_Xor; break;
     case '?': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_Ternary; break;
     case '$': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_KeywordGeneric; break;
     case '@': i += 1; token.kind = TokenBaseKind_Operator;           token.sub_kind = TokenCppKind_KeywordGeneric; break;
     case '=':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_EqEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Eq; }
     }break;
     case '!':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_NotEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Not; }
     }break;
     case '+':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_PlusEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Plus; }
     }break;
     case '-':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '-' && NasrOdinAt(2) == '-'){ i += 3; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else if (NasrOdinAt(1) == '>'){ i += 2; token.sub_kind = TokenCppKind_Arrow; }
      else if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_MinusEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Minus; }
     }break;
     case '*':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_StarEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Star; }
     }break;
     case '/':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_DivEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Div; }
     }break;
     case '%':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '%' && NasrOdinAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_ModEq; }
      else if (NasrOdinAt(1) == '%'){ i += 2; token.sub_kind = TokenCppKind_Mod; }
      else if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_ModEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Mod; }
     }break;
     case '&':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '&' && NasrOdinAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else if (NasrOdinAt(1) == '&'){ i += 2; token.sub_kind = TokenCppKind_AndAnd; }
      else if (NasrOdinAt(1) == '~' && NasrOdinAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else if (NasrOdinAt(1) == '~'){ i += 2; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else{ i += 1; token.sub_kind = TokenCppKind_And; }
     }break;
     case '|':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '|' && NasrOdinAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else if (NasrOdinAt(1) == '|'){ i += 2; token.sub_kind = TokenCppKind_OrOr; }
      else if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else{ i += 1; token.sub_kind = TokenCppKind_Or; }
     }break;
     case '~':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_KeywordGeneric; }
      else{ i += 1; token.sub_kind = TokenCppKind_Tilde; }
     }break;
     case '<':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '<' && NasrOdinAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_LeftLeftEq; }
      else if (NasrOdinAt(1) == '<'){ i += 2; token.sub_kind = TokenCppKind_LeftLeft; }
      else if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_LessEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Less; }
     }break;
     case '>':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '>' && NasrOdinAt(2) == '='){ i += 3; token.sub_kind = TokenCppKind_RightRightEq; }
      else if (NasrOdinAt(1) == '>'){ i += 2; token.sub_kind = TokenCppKind_RightRight; }
      else if (NasrOdinAt(1) == '='){ i += 2; token.sub_kind = TokenCppKind_GrtrEq; }
      else{ i += 1; token.sub_kind = TokenCppKind_Grtr; }
     }break;
     case '.':{
      token.kind = TokenBaseKind_Operator;
      if (NasrOdinAt(1) == '.' && (NasrOdinAt(2) == '<' || NasrOdinAt(2) == '=')){
       i += 3; token.sub_kind = TokenCppKind_DotDotDot;
      }
      else if (NasrOdinAt(1) == '.'){ i += 2; token.sub_kind = TokenCppKind_DotDotDot; }
      else{ i += 1; token.sub_kind = TokenCppKind_Dot; }
     }break;
     default:{
      // Unknown byte or non-identifier Unicode codepoint -> LexError token
      i32 err_len = 1;
      if (c >= 0x80){ nasr_odin_utf8_decode(s, i, n, &err_len); }
      i += err_len;
     }break;
    }
   }
  }

  token.size = i - start;
  token_list_push(arena, list, &token);
  emitted += 1;
 }
#undef NasrOdinAt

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
nasr_lex_odin(Arena *arena, String_Const_u8 text, b32 at_buffer_start){
 Token_List list = {};
 Nasr_Odin_Lex_State state = {};
 nasr_lex_odin_init(&state, text, at_buffer_start);
 nasr_lex_odin_breaks(arena, &list, &state, max_u64);
 return(list);
}

////////////////////////////////
// Code index

function b32
nasr_odin_tok_is(Generic_Parse_State *state, Token *token, char *str){
 return(token != 0 && string_match(string_substring(state->contents, Ii64(token)), SCu8(str)));
}

// Only whitespace (or a leading UTF-8 BOM on line 1) between the start of the line and the token?
function b32
nasr_odin_first_on_line(Generic_Parse_State *state, Token *token){
 for (i64 p = token->pos - 1; p >= 0; p -= 1){
  u8 c = state->contents.str[p];
  if (c == '\n'){ return(true); }
  if (p == 2 && state->contents.str[0] == 0xEF && state->contents.str[1] == 0xBB && state->contents.str[2] == 0xBF){
   return(true);
  }
  if (c != ' ' && c != '\t' && c != '\r'){ return(false); }
 }
 return(true);
}

// Ada_Case / PascalCase heuristic: starts with A-Z and has at least one a-z (distinguishes
// idiomatic Odin type names like Vec3 / String_Builder from ALL_CAPS constants like MAX_SIZE).
function b32
nasr_odin_is_type_name(String_Const_u8 s){
 if (s.size < 2 || s.str[0] < 'A' || s.str[0] > 'Z'){ return(false); }
 for (u64 k = 1; k < s.size; k += 1){
  if (s.str[k] >= 'a' && s.str[k] <= 'z'){ return(true); }
 }
 return(false);
}

function b32
nasr_odin_is_lower_name(String_Const_u8 s){
 return(s.size > 0 && s.str[0] >= 'a' && s.str[0] <= 'z');
}

function Code_Index_Note*
nasr_odin_find_local_note(Code_Index_File *index, String_Const_u8 name){
 for (Code_Index_Note *note = index->note_list.first; note != 0; note = note->next){
  if (string_match(note->text, name)){
   return(note);
  }
 }
 return(0);
}

function b32
nasr_odin_token_ends_rhs(Generic_Parse_State *state, Token **t, i64 m, i64 idx){
 if (idx >= m){ return(true); }
 Token *tok = t[idx];
 return(nasr_odin_first_on_line(state, tok) ||
        tok->kind == TokenBaseKind_StatementClose ||
        tok->kind == TokenBaseKind_ScopeClose);
}

// Classify the RHS of a constant declaration (`name :: rhs` or `name : Type : rhs`).
function Code_Index_Note_Kind
nasr_odin_classify_const_rhs(Code_Index_File *index, Generic_Parse_State *state,
                             Token **t, i64 m, i64 lhs_first, i64 *out_rhs_index){
 i64 r = *out_rhs_index;
 b32 is_type_directive = false;
 while (r < m){
  if (t[r]->kind == TokenBaseKind_Preprocessor){
   if (nasr_odin_tok_is(state, t[r], "#type")){ is_type_directive = true; }
   else if (nasr_odin_tok_is(state, t[r], "#") && r + 1 < m && t[r + 1]->kind == TokenBaseKind_Identifier){
    if (nasr_odin_tok_is(state, t[r + 1], "type")){ is_type_directive = true; }
    r += 1;
   }
   r += 1;
  }
  else{
   break;
  }
 }
 *out_rhs_index = r;
 if (r >= m){ return(CodeIndexNote_Global); }

 Token *rhs = t[r];
 if (nasr_odin_tok_is(state, rhs, "proc")){
  return(is_type_directive ? CodeIndexNote_Type : CodeIndexNote_Function);
 }
 if (rhs->kind == byp_TokenKind_TypeKeyword || rhs->kind == byp_TokenKind_Primitive ||
     is_type_directive ||
     rhs->sub_kind == TokenCppKind_BrackOp || rhs->sub_kind == TokenCppKind_Xor){
  return(CodeIndexNote_Type);
 }

 // Type or proc alias: `Alias :: Existing`, `Alias :: pkg.Type`, `Alias :: Generic(int)`
 if (rhs->kind == TokenBaseKind_Identifier){
  String_Const_u8 rhs_name = string_substring(state->contents, Ii64(rhs));
  i64 after = r + 1;
  b32 is_qualified_pkg_type = false;
  if (after + 1 < m && t[after]->sub_kind == TokenCppKind_Dot &&
      t[after + 1]->kind == TokenBaseKind_Identifier){
   String_Const_u8 member_name = string_substring(state->contents, Ii64(t[after + 1]));
   // `pkg.Type` (lowercase package + Ada_Case type) vs `My_Enum.Value`
   if (nasr_odin_is_lower_name(rhs_name) && nasr_odin_is_type_name(member_name)){
    is_qualified_pkg_type = true;
    rhs_name = member_name;
    after += 2;
   }
  }

  // Bare alias (`Alias :: Other` or `Alias :: pkg.Type`) ending the statement
  if (nasr_odin_token_ends_rhs(state, t, m, after)){
   if (!is_qualified_pkg_type){
    Code_Index_Note *existing = nasr_odin_find_local_note(index, rhs_name);
    if (existing != 0){
     if (existing->note_kind == CodeIndexNote_Type){ return(CodeIndexNote_Type); }
     if (existing->note_kind == CodeIndexNote_Function){ return(CodeIndexNote_Function); }
     return(CodeIndexNote_Global);
    }
   }
   if (is_qualified_pkg_type || nasr_odin_is_type_name(rhs_name)){
    return(CodeIndexNote_Type);
   }
  }
  // Polymorphic type instantiation (`My_List :: List(int)` / `My_Arr :: sa.Small_Array(16, int)`)
  else if (after < m && t[after]->sub_kind == TokenCppKind_ParenOp &&
           (is_qualified_pkg_type || nasr_odin_is_type_name(rhs_name))){
   String_Const_u8 lhs_name = string_substring(state->contents, Ii64(t[lhs_first]));
   if (nasr_odin_is_type_name(lhs_name)){
    i32 pnest = 0;
    i64 j = after;
    for (; j < m; j += 1){
     if (t[j]->kind == TokenBaseKind_ParentheticalOpen){ pnest += 1; }
     else if (t[j]->kind == TokenBaseKind_ParentheticalClose){
      pnest -= 1;
      if (pnest == 0){ j += 1; break; }
     }
    }
    if (pnest == 0 && nasr_odin_token_ends_rhs(state, t, m, j)){
     return(CodeIndexNote_Type);
    }
   }
  }
 }

 return(CodeIndexNote_Global);
}

function void
nasr_odin_index_enum_members(Code_Index_File *index, Generic_Parse_State *state, Token **t, i64 m, i64 k){
 // t[k] is "enum": skip the backing type up to "{"
 for (; k < m && t[k]->kind != TokenBaseKind_ScopeOpen; k += 1){
  if (t[k]->kind == TokenBaseKind_StatementClose || t[k]->kind == TokenBaseKind_ScopeClose){ return; }
 }
 if (k >= m){ return; }
 k += 1;
 b32 expect_member = true;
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
  if (nest > 0){ continue; }
  if (token->sub_kind == TokenCppKind_Comma){ expect_member = true; continue; }
  if (expect_member && token->kind == TokenBaseKind_Identifier){
   index_new_note(index, state, Ii64(token), CodeIndexNote_Enum, 0);
  }
  expect_member = false;
 }
}

enum Nasr_Odin_Scope_Kind{
 NasrOdinScope_Other = 0,
 NasrOdinScope_When,
 NasrOdinScope_Foreign,
};

function void
nasr_odin_index(Code_Index_File *index, Generic_Parse_State *state){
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

 // Track { } scopes so top-level `when` / `else` / `foreign` blocks stay in file scope.
 i32 depth = 0;
 i32 file_scope_depth = 0; // how many outermost open braces are file-scope blocks
 Nasr_Odin_Scope_Kind scope_stack[64] = {};
 Nasr_Odin_Scope_Kind pending_scope = NasrOdinScope_Other;
 b32 just_closed_when = false;
 i32 paren_depth = 0; // ( ) [ ]: multi-line proc parameters aren't declarations

 for (i64 k = 0; k < m; k += 1){
  Token *token = t[k];
  b32 in_file_scope = (depth == file_scope_depth);

  if (token->kind == TokenBaseKind_ScopeOpen){
   Nasr_Odin_Scope_Kind sk = (in_file_scope && paren_depth == 0) ? pending_scope : NasrOdinScope_Other;
   if (depth < ArrayCount(scope_stack)){ scope_stack[depth] = sk; }
   if (in_file_scope && sk != NasrOdinScope_Other){ file_scope_depth = depth + 1; }
   depth += 1;
   pending_scope = NasrOdinScope_Other;
   just_closed_when = false;
   continue;
  }
  if (token->kind == TokenBaseKind_ScopeClose){
   if (depth > 0){
    depth -= 1;
    Nasr_Odin_Scope_Kind closed = (depth < ArrayCount(scope_stack)) ? scope_stack[depth] : NasrOdinScope_Other;
    if (file_scope_depth > depth){ file_scope_depth = depth; }
    just_closed_when = (depth == file_scope_depth && closed == NasrOdinScope_When);
   }
   else{
    just_closed_when = false;
   }
   pending_scope = NasrOdinScope_Other;
   continue;
  }
  if (token->kind == TokenBaseKind_ParentheticalOpen){
   paren_depth += 1;
   just_closed_when = false;
   continue;
  }
  if (token->kind == TokenBaseKind_ParentheticalClose){
   paren_depth -= (paren_depth > 0);
   just_closed_when = false;
   continue;
  }

  if (in_file_scope && paren_depth == 0){
   if (nasr_odin_tok_is(state, token, "when")){
    pending_scope = NasrOdinScope_When;
    just_closed_when = false;
    continue;
   }
   if (nasr_odin_tok_is(state, token, "foreign")){
    pending_scope = NasrOdinScope_Foreign;
    just_closed_when = false;
    continue;
   }
   if (just_closed_when && nasr_odin_tok_is(state, token, "else")){
    pending_scope = NasrOdinScope_When;
    just_closed_when = false;
    continue;
   }
   if (token->kind == byp_TokenKind_TypeKeyword ||
       token->sub_kind == TokenCppKind_Colon ||
       token->sub_kind == TokenCppKind_Eq ||
       nasr_odin_tok_is(state, token, "import")){
    pending_scope = NasrOdinScope_Other;
   }
  }
  just_closed_when = false;

  if (token->kind != TokenBaseKind_Identifier || k + 1 >= m || paren_depth > 0){ continue; }

  // Declarations start a statement. Odin has no ';' at line ends, so "first on its line"
  // counts, as does following an attribute: @(private) foo :: ..., @private foo :: ...
  Token *prev = (k > 0) ? t[k - 1] : 0;
  b32 at_start = (prev == 0 || nasr_odin_first_on_line(state, token) ||
                  prev->kind == TokenBaseKind_StatementClose ||
                  prev->kind == TokenBaseKind_ScopeOpen ||
                  prev->kind == TokenBaseKind_ScopeClose);
  if (!at_start && prev->kind == TokenBaseKind_Identifier && k >= 2 && nasr_odin_tok_is(state, t[k - 2], "@")){
   at_start = true;
  }
  if (!at_start && prev->sub_kind == TokenCppKind_ParenCl){
   i32 level = 0;
   for (i64 j = k - 1; j >= 0; j -= 1){
    if (t[j]->kind == TokenBaseKind_ParentheticalClose){ level += 1; }
    else if (t[j]->kind == TokenBaseKind_ParentheticalOpen){
     level -= 1;
     if (level == 0){
      at_start = (j > 0 && nasr_odin_tok_is(state, t[j - 1], "@"));
      break;
     }
    }
   }
  }
  if (!at_start){ continue; }

  // Collect LHS comma-separated identifiers: `a, b, c : ...`
  i64 name_start = k;
  i64 p = k + 1;
  while (p + 1 < m && t[p]->sub_kind == TokenCppKind_Comma && t[p + 1]->kind == TokenBaseKind_Identifier){
   p += 2;
  }
  if (p >= m || t[p]->sub_kind != TokenCppKind_Colon){ continue; }

  // Determine whether this is a constant (`:` ... `:`) or variable (`:` ... `=` / `:` Type).
  b32 is_const = false;
  i64 rhs_index = -1;
  if (p + 1 < m && t[p + 1]->sub_kind == TokenCppKind_Colon){
   is_const = true;
   rhs_index = p + 2;
  }
  else if (p + 1 < m && t[p + 1]->sub_kind == TokenCppKind_Eq){
   is_const = false;
  }
  else{
   // Typed declaration: scan the type expression for a second `:` (`name : Type : rhs`).
   i32 tnest = 0;
   for (i64 q = p + 1; q < m; q += 1){
    Token *qt = t[q];
    if (tnest == 0){
     if (qt->sub_kind == TokenCppKind_Colon){
      is_const = true;
      rhs_index = q + 1;
      break;
     }
     if (qt->sub_kind == TokenCppKind_Eq ||
         qt->kind == TokenBaseKind_StatementClose ||
         qt->kind == TokenBaseKind_ScopeClose ||
         qt->kind == byp_TokenKind_ControlFlow){
      break;
     }
     if (q > p + 1 && nasr_odin_first_on_line(state, qt)){
      break;
     }
    }
    if (qt->kind == TokenBaseKind_ScopeOpen || qt->kind == TokenBaseKind_ParentheticalOpen){ tnest += 1; }
    else if (qt->kind == TokenBaseKind_ScopeClose || qt->kind == TokenBaseKind_ParentheticalClose){
     if (tnest == 0){ break; }
     tnest -= 1;
    }
   }
  }

  if (is_const){
   Code_Index_Note_Kind kind = nasr_odin_classify_const_rhs(index, state, t, m, name_start, &rhs_index);
   for (i64 j = name_start; j < p; j += 2){
    index_new_note(index, state, Ii64(t[j]), kind, 0);
   }
   if (rhs_index < m && t[rhs_index]->sub_kind == TokenCppKind_Enum){
    nasr_odin_index_enum_members(index, state, t, m, rhs_index);
   }
   k = p;
  }
  else if (in_file_scope){
   // name : T = v, name := v, name : T (file-scope variables, including top-level when/foreign)
   for (i64 j = name_start; j < p; j += 2){
    index_new_note(index, state, Ii64(t[j]), CodeIndexNote_Global, 0);
   }
   k = p;
  }
 }

 index->note_array = code_index_note_ptr_array_from_list(state->arena, &index->note_list);
}

////////////////////////////////
// Dispatch

function b32
nasr_buffer_is_odin(Application_Links *app, Buffer_ID buffer){
 return(nasr_buffer_language(app, buffer) == NasrLang_Odin);
}
