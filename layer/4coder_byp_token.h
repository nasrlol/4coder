#if !defined(FCODER_BYP_TOKEN_H)
#define FCODER_BYP_TOKEN_H

enum{
 byp_TokenKind_Primitive = 16,
 byp_TokenKind_ControlFlow = 17,
 byp_TokenKind_Struct = 18,
 // NOTE(nasr): Odin struct/union/enum/proc/...: struct color, but no "};" auto-insert
 byp_TokenKind_TypeKeyword = 19,
};

// NOTE(nasr): set by the Rust lexer on an identifier directly followed by `!` (a macro call), so it
// gets the macro color even when the macro is defined outside the code index. High bit, clear of
// the core's TokenBaseFlag values.
enum{
 nasr_TokenFlag_MacroCall = (1 << 15),
};

#endif
