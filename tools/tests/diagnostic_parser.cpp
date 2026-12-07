// From the repository root:
// c++ -std=c++11 -O2 -Wno-write-strings -Ilayer/custom tools/tests/diagnostic_parser.cpp -o /tmp/test-diagnostics
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "4coder_default_include.h"
#include "4coder_base_types.cpp"
#include "4coder_malloc_allocator.cpp"
#include "4coder_diagnostic_parser.cpp"

struct Example{
 const char *input, *file;
 int line, column;
 const char *message;
 bool secondary;
 const char *heading;
};

int main(){
 const Example cases[] = {
  {"src/a.c:7:13: error: bad: value", "src/a.c", 7, 13, "error: bad: value"},
  {"include/a.h:7: note: see here", "include/a.h", 7, 0, "note: see here", true},
  {"foo.c:2:notice this", "foo.c", 2, 0, "notice this"},
  {"src/α β.cpp:3:7:warning: α", "src/α β.cpp", 3, 7, "warning: α"},
  {"my:part.cpp:31:5: bad", "my:part.cpp", 31, 5, "bad"},
  {"C:\\work (old)\\x.c:7:3: fatal error: missing", "C:\\work (old)\\x.c", 7, 3, "fatal error: missing"},
  {"1>C:\\my project\\x.cpp(8, 3) : error C2143: bad", "C:\\my project\\x.cpp", 8, 3, "error C2143: bad"},
  {"a.cpp(9): message", "a.cpp", 9, 0, "message"},
  {"a.cpp(9,3):note: old", "a.cpp", 9, 3, "note: old", true},
  {"C:\\dir (1)\\a.odin(9:11) Syntax Error: bad", "C:\\dir (1)\\a.odin", 9, 11, "Syntax Error: bad"},
  {"test.odin(9:11) Error: invalid call", "test.odin", 9, 11, "Error: invalid call"},
  {"test.odin:9:11: Warning: unused", "test.odin", 9, 11, "Warning: unused"},
  {" --> src/main.rs:11:27\r", "src/main.rs", 11, 27, "error[E0308]: mismatched types", false, "error[E0308]: mismatched types"},
  {"\t::: C:\\src\\lib.rs:5:2", "C:\\src\\lib.rs", 5, 2, "", true},
  {" --> lib.rs:6:2", "lib.rs", 6, 2, "help: use this", true, "help: use this"},
  {" --> lib.rs:6:2", "lib.rs", 6, 2, "", false, "   | unrelated snippet"},
  {"src/main.rs:11:27: error[E0308]: mismatched types", "src/main.rs", 11, 27, "error[E0308]: mismatched types"},
  {"\x1b[1m\x1b[Ksrc/a.c:2:3:\x1b[m \x1b[31merror:\x1b[m text", "src/a.c", 2, 3, "error: text"},
  {"\x1b]8;;file:///tmp/one.c\aone.c\x1b]8;;\x1b\\:10:5: error", "one.c", 10, 5, "error"},
  {"other.go:12:8: undefined: thing", "other.go", 12, 8, "undefined: thing"},
  {"a.zig:5:9: error: example", "a.zig", 5, 9, "error: example"},
  {"*scratch*:3:1: result 4:3:", "*scratch*", 3, 1, "result 4:3:"},
  {"README:12: matched line", "README", 12, 0, "matched line"},
  {"a+b:2147483647:1", "a+b", 2147483647, 1, ""},
  {"\"weird(12):3 name.cpp\"(1,2):fail", "weird(12):3 name.cpp", 1, 2, "fail"},
  {"ms.cs(1,2,3,4): error CS01: bad", "ms.cs", 1, 2, "error CS01: bad"},
  {"ms.cs(5,2,3,1): bad", 0}, {"foo.c:1:-2: bad", 0},
  {" --> src/a.rs:1:bogus", 0}, {"  a.c:3:8: error: bad", "a.c", 3, 8, "error: bad"},
  {"1>", 0}, {"", 0}, {"\t\r", 0}, {"foo.c:0:1: error", 0},
  {"foo.c:2:0: error", 0}, {"foo.c:2147483648:2: error", 0},
  {"foo.c:1:999999999999999999999: error", 0}, {"foo.c:1:2x: error", 0},
  {"foo.c:word:2: error", 0}, {"foo.c(-2,1): error", 0},
  {"foo.c(3:x) Error: bad", 0}, {"foo.c(9,0): error", 0},
  {"error[E0308]: mismatched types", 0}, {"  | example.rs:3:4", 0},
  {"  12 | panic!(\"sample.rs:4:2\");", 0}, {"    from header.h:2:", 0},
  {"In file included from header.h:2:", 0}, {"12:03:04", 0}, {"https://host:42:1", 0},
  {"\x1b[31", 0}, {"\x1b]8;;broken", 0}, {"note: src.rs:2:4", 0},
 };
 Arena arena = make_arena_malloc();
 for(const Example &c : cases){
  Parsed_Jump got = parse_jump_location(&arena, SCu8((char*)c.input));
  if(got.has_rust_arrow && c.heading){ diagnostic_attach_heading(&arena, &got, SCu8((char*)c.heading)); }
  if(!!got.success != !!c.file || (c.file &&
      (!string_match(got.location.file, SCu8((char*)c.file)) || got.location.line != c.line ||
       got.location.column != c.column || !!got.is_sub_jump != c.secondary ||
       !string_match(got.message, SCu8((char*)c.message))))){
   fprintf(stderr,"Unexpected parse for [%s]\n", c.input);
   return 1;
  }
 }
 linalloc_clear(&arena);
 printf("%zu diagnostic cases passed\n", sizeof(cases)/sizeof(cases[0]));
}
