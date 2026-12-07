// Human-readable build output and 4coder's file:line:column: search results.
// Returned slices borrow either the input or the caller's scratch arena.
function u64
diagnostic_escape_end(String_Const_u8 s, u64 at){
 u8 kind = string_get_character(s, at + 1);
 if(kind == '['){
  u64 i = at + 2;
  while(i < s.size && s.str[i] >= 0x20 && s.str[i] <= 0x3f){ ++i; }
  if(i < s.size && s.str[i] >= 0x40 && s.str[i] <= 0x7e){ return i + 1; }
 }else if(kind == ']'){
  for(u64 i = at + 2; i < s.size; ++i){
   if(s.str[i] == 7){ return i + 1; }
   if(s.str[i] == 27 && string_get_character(s, i + 1) == '\\'){ return i + 2; }
  }
 }
 return at;
}

function String_Const_u8
diagnostic_text(Arena *arena, String_Const_u8 s){
 u64 first = string_find_first(s, (u8)27);
 if(first == s.size){ return s; }
 u8 *out = push_array(arena, u8, s.size);
 block_copy(out, s.str, first);
 u64 size = first;
 for(u64 i = first; i < s.size;){
  if(s.str[i] == 27){
   u64 next = diagnostic_escape_end(s, i);
   if(next == i){ return {}; } // Incomplete or unrecognized control sequence.
   i = next;
  }else{
   out[size++] = s.str[i++];
  }
 }
 return SCu8(out, size);
}

function void
diagnostic_spaces(String_Const_u8 s, u64 *at){
 while(*at < s.size && (s.str[*at] == ' ' || s.str[*at] == '\t')){ ++*at; }
}

function b32
diagnostic_number(String_Const_u8 s, u64 *at, i32 *out){
 i32 value = 0;
 while(*at < s.size && character_is_base10(s.str[*at])){
  i32 digit = s.str[(*at)++] - '0';
  if(value > (max_i32 - digit)/10){ return false; }
  value = value*10 + digit;
 }
 *out = value;
 return value > 0;
}

enum Diagnostic_Heading{
 Diagnostic_NoHeading, Diagnostic_Primary, Diagnostic_Secondary,
};

function Diagnostic_Heading
diagnostic_heading(String_Const_u8 s){
 u64 colon = string_find_first(s, ':');
 if(colon == s.size){ return Diagnostic_NoHeading; }
 String_Const_u8 label = string_prefix(s, colon);
 // rustc includes the diagnostic code in the heading, e.g. error[E0308].
 u64 bracket = string_find_first(label, '[');
 if(bracket < label.size && label.str[label.size - 1] == ']'){ label = string_prefix(label, bracket); }
 if(string_match_insensitive(label, string_u8_litexpr("error")) ||
    string_match_insensitive(label, string_u8_litexpr("warning")) ||
    string_match_insensitive(label, string_u8_litexpr("syntax error")) ||
    string_match_insensitive(label, string_u8_litexpr("fatal error"))){ return Diagnostic_Primary; }
 if(string_match_insensitive(label, string_u8_litexpr("note")) ||
    string_match_insensitive(label, string_u8_litexpr("help"))){ return Diagnostic_Secondary; }
 return Diagnostic_NoHeading;
}

function Parsed_Jump
parse_jump_location(Arena *arena, String_Const_u8 raw){
 String_Const_u8 clean = diagnostic_text(arena, raw);
 String_Const_u8 s = string_skip_chop_whitespace(clean);
 if(s.size == 0){ return {}; }
 Parsed_Jump jump = {};
 b32 indented = s.str != clean.str;
 b32 secondary_span = string_match(string_prefix(s, 3), string_u8_litexpr(":::"));
 jump.has_rust_arrow = secondary_span || string_match(string_prefix(s, 3), string_u8_litexpr("-->"));
 if(jump.has_rust_arrow){
  s = string_skip_chop_whitespace(string_skip(s, 3));
 }else{
  // MSBuild can prefix diagnostics with the parallel build node number.
  u64 node = 0;
  while(node < s.size && character_is_base10(s.str[node])){ ++node; }
  if(node && string_get_character(s, node) == '>'){ s = string_skip_chop_whitespace(string_skip(s, node + 1)); }
 }
 if(!s.size || s.str[0] == '|' || s.str[0] == '=' || s.str[0] == '^' ||
    string_match(string_prefix(s, 22), string_u8_litexpr("In file included from ")) ||
    string_match(string_prefix(s, 5), string_u8_litexpr("from "))){ return {}; }
 u64 start = 0;
 u64 name_end = 0;
 u64 i = 0;
 if(s.str[0] == '"' || s.str[0] == '\''){
  start = 1;
  i = start;
  while(i < s.size && s.str[i] != s.str[0]){ ++i; }
  if(i == s.size){ return {}; }
  name_end = i++;
 }
 for(; i < s.size; ++i){
  u8 sep = s.str[i];
  if(sep < ' ' || sep == '|' || (name_end && sep != ':' && sep != '(')){ return {}; }
  if(sep != ':' && sep != '('){ continue; }
  u64 end = i + 1;
  if(sep == '('){ diagnostic_spaces(s, &end); }
  if(!character_is_base10(string_get_character(s, end))){
   if(sep == ':'){
    if(i == 1 && character_is_alpha(s.str[0]) && character_is_slash(string_get_character(s, end))){ continue; }
    // A colon in a Unix filename is ambiguous. Accept a subsequent path component
    // or extension, but do not consume diagnostic prose or malformed coordinates.
    u64 j = end;
    while(j < s.size && !character_is_whitespace(s.str[j]) && s.str[j] != ':' &&
          s.str[j] != '.' && !character_is_slash(s.str[j])){ ++j; }
    if(j == end && string_match(string_prefix(string_skip(s, end), 2), string_u8_litexpr("//"))){ return {}; }
    if(j == s.size || !(s.str[j] == '.' || character_is_slash(s.str[j]))){ return {}; }
   }
   continue;
  }

  i32 line = 0, col = 0;
  if(!diagnostic_number(s, &end, &line)){ if(sep == '('){ continue; } return {}; }
  if(sep == '('){
   diagnostic_spaces(s, &end);
   u8 coord_sep = string_get_character(s, end);
   if(coord_sep == ',' || coord_sep == ':'){
    ++end;
    diagnostic_spaces(s, &end);
    if(!diagnostic_number(s, &end, &col)){ continue; }
    diagnostic_spaces(s, &end);
   }
   // MSBuild also accepts a four-coordinate source range. Jump to its start.
   if(coord_sep == ',' && string_get_character(s, end) == ','){
    i32 end_line = 0, end_col = 0;
    ++end;
    diagnostic_spaces(s, &end);
    if(!diagnostic_number(s, &end, &end_line)){ continue; }
    diagnostic_spaces(s, &end);
    if(string_get_character(s, end) != ','){ continue; }
    ++end;
    diagnostic_spaces(s, &end);
    if(!diagnostic_number(s, &end, &end_col) || end_line < line ||
       (end_line == line && end_col < col)){ continue; }
    diagnostic_spaces(s, &end);
   }
   if(string_get_character(s, end) != ')'){ continue; }
   ++end;
   diagnostic_spaces(s, &end);
   if(string_get_character(s, end) == ':'){ ++end; }
   else if(end < s.size && diagnostic_heading(string_skip(s, end)) == Diagnostic_NoHeading){ continue; }

  }else{
   u8 sign = string_get_character(s, end + 1);
   if(string_get_character(s, end) == ':' && (sign == '-' || sign == '+') &&
      character_is_base10(string_get_character(s, end + 2))){ return {}; }
   if(string_get_character(s, end) == ':' && character_is_base10(string_get_character(s, end + 1))){
    ++end;
    if(!diagnostic_number(s, &end, &col)){ return {}; }
   }
   if(end < s.size){
    if(s.str[end] != ':'){ return {}; }
    ++end;
   }
  }
  String_Const_u8 file = string_skip_chop_whitespace(SCu8(s.str + start, (name_end ? name_end : i) - start));
  if(!file.size || string_is_integer(file, 10)){ return {}; }
  jump.location = {file, line, col};
  jump.message = string_skip_chop_whitespace(string_skip(s, end));
  if(jump.has_rust_arrow && (sep != ':' || jump.message.size)){ return {}; }
  Diagnostic_Heading heading = diagnostic_heading(jump.message);
  jump.is_sub_jump = secondary_span || heading == Diagnostic_Secondary ||
                     (indented && !jump.has_rust_arrow && heading == Diagnostic_NoHeading);
  jump.codepoint_column = jump.has_rust_arrow || (heading != Diagnostic_NoHeading &&
      (string_match(string_postfix(file, 3), string_u8_litexpr(".rs")) ||
       string_match(string_postfix(file, 5), string_u8_litexpr(".odin"))));
  jump.success = true;
  return jump;
 }
 return {};
}

// A Rust span line contains the location only. Pair it with its adjacent heading
// without borrowing a message from another diagnostic or a source excerpt.
function void
diagnostic_attach_heading(Arena *arena, Parsed_Jump *jump, String_Const_u8 previous){
 String_Const_u8 heading = string_skip_chop_whitespace(diagnostic_text(arena, previous));
 if(string_match(string_prefix(heading, 2), string_u8_litexpr("= "))){ heading = string_skip(heading, 2); }
 Diagnostic_Heading kind = diagnostic_heading(heading);
 if(kind != Diagnostic_NoHeading){
  jump->message = heading;
  jump->has_previous_heading = true;
  jump->is_sub_jump |= (kind == Diagnostic_Secondary);
 }
}
