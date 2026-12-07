// NOTE(nasr): Per-buffer language. Decided once from the file extension (lazily, on first
// query) and cached in the buffer's managed scope; used by the file bar's "(Lang)" segment.

struct Nasr_Language_Info{
 Nasr_Language lang;
 char *name;
 char *extensions; // '.'-separated, like treat_as_code
};

global Nasr_Language_Info nasr_language_table[] = {
 {NasrLang_C,           "C",           ".c"},
 {NasrLang_Cpp,         "C++",         ".cpp.cc.cxx.hpp.hh.hxx.inl"},
 {NasrLang_CHeader,     "C/C++",       ".h"},
 {NasrLang_Rust,        "Rust",        ".rs"},
 {NasrLang_Jai,         "Jai",         ".jai"},
 {NasrLang_Odin,        "Odin",        ".odin"},
 {NasrLang_CSharp,      "C#",          ".cs"},
 {NasrLang_Java,        "Java",        ".java"},
 {NasrLang_Glsl,        "GLSL",        ".glsl.vert.frag.geom.comp"},
 {NasrLang_Hlsl,        "HLSL",        ".hlsl"},
 {NasrLang_Markdown,    "Markdown",    ".md"},
 {NasrLang_4coder,      "4coder",      ".4coder"},
 {NasrLang_Shell,       "Shell",       ".sh.bash.zsh.fish"},
 {NasrLang_Batch,       "Batch",       ".bat.cmd"},
 {NasrLang_Python,      "Python",      ".py"},
 {NasrLang_JavaScript,  "JavaScript",  ".js"},
 {NasrLang_TypeScript,  "TypeScript",  ".ts"},
 {NasrLang_Json,        "JSON",        ".json"},
 {NasrLang_Text,        "Text",        ".txt"},
};

function Nasr_Language
nasr_language_from_file_name(String_Const_u8 file_name){
 Nasr_Language result = NasrLang_Fundamental;
 if (file_name.size == 0){
  return(NasrLang_Special);
 }
 String_Const_u8 ext = string_file_extension(file_name);
 if (ext.size == 0){
  return(result);
 }
 for (i32 i = 0; i < ArrayCount(nasr_language_table); i += 1){
  String_Const_u8 list = SCu8(nasr_language_table[i].extensions);
  // walk ".a.b.c"
  for (u64 at = 0; at < list.size;){
   u64 start = at + 1;
   u64 end = start;
   for (; end < list.size && list.str[end] != '.'; end += 1);
   if (string_match(ext, SCu8(list.str + start, end - start))){
    return(nasr_language_table[i].lang);
   }
   at = end;
  }
 }
 return(result);
}

function String_Const_u8
nasr_language_name(Nasr_Language lang){
 String_Const_u8 result = string_u8_litexpr("Fundamental");
 if (lang == NasrLang_Special){
  result = string_u8_litexpr("Special");
 }
 for (i32 i = 0; i < ArrayCount(nasr_language_table); i += 1){
  if (nasr_language_table[i].lang == lang){
   result = SCu8(nasr_language_table[i].name);
   break;
  }
 }
 return(result);
}

function Nasr_Language
nasr_buffer_language(Application_Links *app, Buffer_ID buffer){
 Nasr_Language result = NasrLang_Unknown;
 Managed_Scope scope = buffer_get_managed_scope(app, buffer);
 Nasr_Language *ptr = scope_attachment(app, scope, buffer_nasr_language, Nasr_Language);
 if (ptr != 0){
  if (*ptr == NasrLang_Unknown){
   Scratch_Block scratch(app);
   *ptr = nasr_language_from_file_name(push_buffer_file_name(app, scratch, buffer));
  }
  result = *ptr;
 }
 return(result);
}

//~ NOTE(nasr): lexer / indexer dispatch, used by the default hooks (async full lex, incremental
// relex, code index tick). Odin and Rust have hand-written lexers, everything else gets the
// generated C++ lexer.

function Nasr_Language
nasr_buffer_lexer(Application_Links *app, Buffer_ID buffer){
 Nasr_Language lang = nasr_buffer_language(app, buffer);
 if (lang == NasrLang_Odin || lang == NasrLang_Rust){ return(lang); }
 return(NasrLang_Cpp);
}

function void
nasr_lex_init(Nasr_Lex_State *state, Nasr_Language lexer, String_Const_u8 text){
 block_zero_struct(state);
 state->lexer = lexer;
 switch (lexer){
  case NasrLang_Odin: nasr_lex_odin_init(&state->odin, text, true); break;
  case NasrLang_Rust: nasr_lex_rust_init(&state->rust, text, true); break;
  default:            lex_full_input_cpp_init(&state->cpp, text); break;
 }
}

function b32
nasr_lex_breaks(Arena *arena, Token_List *list, Nasr_Lex_State *state, u64 max){
 switch (state->lexer){
  case NasrLang_Odin: return(nasr_lex_odin_breaks(arena, list, &state->odin, max));
  case NasrLang_Rust: return(nasr_lex_rust_breaks(arena, list, &state->rust, max));
  default:            return(lex_full_input_cpp_breaks(arena, list, &state->cpp, max));
 }
}

// NOTE(nasr): at_buffer_start: the text begins at offset 0 of the buffer (BOM / shebang handling)
function Token_List
nasr_lex_text(Arena *arena, Nasr_Language lexer, String_Const_u8 text, b32 at_buffer_start){
 switch (lexer){
  case NasrLang_Odin: return(nasr_lex_odin(arena, text, at_buffer_start));
  case NasrLang_Rust: return(nasr_lex_rust(arena, text, at_buffer_start));
  default:            return(lex_full_input_cpp(arena, text));
 }
}

// NOTE(nasr): after generic_parse_full_input_breaks; the C++ parse already ran for NasrLang_Cpp
function void
nasr_index_language(Code_Index_File *index, Generic_Parse_State *state, Nasr_Language lexer){
 switch (lexer){
  case NasrLang_Odin: nasr_odin_index(index, state); break;
  case NasrLang_Rust: nasr_rust_index(index, state); break;
 }
}
