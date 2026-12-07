function b32
lex_is_binary(u8 c){
 return(c == '0' || c == '1');
}

function b32
lex_is_octal(u8 c){
 return('0' <= c && c <= '7');
}

function b32
lex_is_digit(u8 c){
 return('0' <= c && c <= '9');
}

function b32
lex_is_hex(u8 c){
 return(lex_is_digit(c) || ('a' <= c && c <= 'f') || ('A' <= c && c <= 'F'));
}

function b32
lex_is_ascii_ident(u8 c){
 return(character_is_alpha(c) || lex_is_digit(c));
}

// Decode one UTF-8 codepoint starting at s[i]. Invalid sequences return 0xFFFD with length 1.
function u32
lex_utf8_decode(u8 *s, i64 i, i64 n, i32 *out_len){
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
lex_is_unicode_letter(u32 cp){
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
lex_is_unicode_ident_cont(u32 cp){
 if (cp < 0x80){ return(lex_is_ascii_ident((u8)cp)); }
 if (lex_is_unicode_letter(cp)){ return(true); }
 if (cp >= 0x0300 && cp <= 0x036F){ return(true); } // Combining Diacritical Marks
 return(false);
}

function b32
lex_is_ident_start_at(u8 *s, i64 i, i64 n, i32 *out_len){
 if (i >= n){ *out_len = 0; return(false); }
 if (s[i] < 0x80){
  *out_len = 1;
  return(character_is_alpha(s[i]));
 }
 u32 cp = lex_utf8_decode(s, i, n, out_len);
 return(lex_is_unicode_letter(cp));
}

function b32
lex_is_ident_at(u8 *s, i64 i, i64 n, i32 *out_len){
 if (i >= n){ *out_len = 0; return(false); }
 if (s[i] < 0x80){
  *out_len = 1;
  return(lex_is_ascii_ident(s[i]));
 }
 u32 cp = lex_utf8_decode(s, i, n, out_len);
 return(lex_is_unicode_ident_cont(cp));
}

function b32
lex_token_matches(Generic_Parse_State *state, Token *token, char *str){
 return(token != 0 && string_match(string_substring(state->contents, Ii64(token)), SCu8(str)));
}
