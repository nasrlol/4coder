#if !defined(FCODER_NASR_LEX_DISPATCH_H)
#define FCODER_NASR_LEX_DISPATCH_H

// NOTE(nasr): included from custom/4coder_default_hooks.cpp, after generated/lexer_cpp.cpp has
// defined Lex_State_Cpp. Implemented in 4coder_nasr_language.cpp.

// Per-buffer languages, including those that share the C++ lexer.
typedef i32 Nasr_Language;
enum{
 NasrLang_Unknown = 0, // not decided yet
 NasrLang_Fundamental, // a file with an extension we don't know
 NasrLang_Special,     // no file (*scratch*, *compilation*, ...)
 NasrLang_Text,
 NasrLang_C,
 NasrLang_Cpp,
 NasrLang_CHeader,
 NasrLang_Rust,
 NasrLang_Jai,
 NasrLang_CSharp,
 NasrLang_Java,
 NasrLang_Glsl,
 NasrLang_Hlsl,
 NasrLang_Markdown,
 NasrLang_4coder,
 NasrLang_Shell,
 NasrLang_Batch,
 NasrLang_Python,
 NasrLang_JavaScript,
 NasrLang_TypeScript,
 NasrLang_Json,
 NasrLang_Odin,
};

// NOTE(nasr): forward declared so the default hooks can use it
function Nasr_Language nasr_buffer_language(Application_Links *app, Buffer_ID buffer);

// Both incremental text lexers resume at a byte offset and emit EOF once.
struct Text_Lex_State{
 u8 *s;
 i64 n;
 i64 i;
 i64 shebang_pos;
 b32 at_buffer_start;
 b32 started;
 b32 emitted_eof;
};
function void nasr_lex_odin_init(Text_Lex_State *state, String_Const_u8 text, b32 at_buffer_start = true);
function b32 nasr_lex_odin_breaks(Arena *arena, Token_List *list, Text_Lex_State *state, u64 max);
function Token_List nasr_lex_odin(Arena *arena, String_Const_u8 text, b32 at_buffer_start = true);
function void nasr_odin_index(Code_Index_File *index, Generic_Parse_State *state);

function void nasr_lex_rust_init(Text_Lex_State *state, String_Const_u8 text, b32 at_buffer_start = true);
function b32 nasr_lex_rust_breaks(Arena *arena, Token_List *list, Text_Lex_State *state, u64 max);
function Token_List nasr_lex_rust(Arena *arena, String_Const_u8 text, b32 at_buffer_start = true);
function void nasr_rust_index(Code_Index_File *index, Generic_Parse_State *state);

// NOTE(nasr): lexer / indexer dispatch.
// nasr_buffer_lexer is NasrLang_Odin or NasrLang_Rust for the hand-written lexers, otherwise
// NasrLang_Cpp (the generated C++ lexer every other buffer uses).
struct Nasr_Lex_State{
 Nasr_Language lexer;
 Lex_State_Cpp cpp;
 Text_Lex_State odin;
 Text_Lex_State rust;
};
function Nasr_Language nasr_buffer_lexer(Application_Links *app, Buffer_ID buffer);
function void nasr_lex_init(Nasr_Lex_State *state, Nasr_Language lexer, String_Const_u8 text);
function b32 nasr_lex_breaks(Arena *arena, Token_List *list, Nasr_Lex_State *state, u64 max);
function Token_List nasr_lex_text(Arena *arena, Nasr_Language lexer, String_Const_u8 text, b32 at_buffer_start);
function void nasr_index_language(Code_Index_File *index, Generic_Parse_State *state, Nasr_Language lexer);

#endif
