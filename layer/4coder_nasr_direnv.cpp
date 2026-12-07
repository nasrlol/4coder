//~ NOTE(nasr): direnv. When a project loads, run `direnv export json` in its directory and apply
// the result to 4coder's own environment. Build commands and `:!` run through /bin/sh with this
// process's environment, so they get the project's nix dev shell (`use flake` in .envrc) without
// starting 4coder from inside it. Switching projects unloads the old one: direnv computes the diff
// from the DIRENV_* variables it left in the environment.
//
// The export runs on the async thread (a cold nix evaluation can take a while), the tick polls for
// the result and applies it on the main thread. Disable with `nasr_disable_direnv`.

#if OS_LINUX || OS_MAC
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#endif

struct Nasr_Direnv_Result{
 char *out; // stdout: the json diff (malloc)
 char *err; // stderr: direnv's status / error lines (malloc)
 i32 exit_code;
};

struct Nasr_Direnv_State{
 b32 in_flight;
 b32 force;   // reload on the next tick even if the project dir didn't change
 b32 active;  // an .envrc is currently loaded
 u8 dir[4096];
 i64 dir_size;
 char command[8192]; // read by the worker, only written while nothing is in flight
 Nasr_Direnv_Result *result; // published by the worker with an atomic store
};
global Nasr_Direnv_State nasr_direnv;

#if OS_LINUX || OS_MAC

function char*
nasr_direnv_read_all(FILE *file){
 size_t cap = 4096;
 size_t size = 0;
 char *buffer = (char*)malloc(cap);
 if(buffer == 0){ return 0; }
 for(;;){
  if(size + 1 >= cap){
   char *grown = (char*)realloc(buffer, cap*2);
   if(grown == 0){ break; }
   buffer = grown;
   cap *= 2;
  }
  size_t got = fread(buffer + size, 1, cap - size - 1, file);
  if(got == 0){ break; }
  size += got;
 }
 buffer[size] = 0;
 return buffer;
}

// NOTE(nasr): async thread. No 4coder API calls in here, only libc.
function void
nasr_direnv_task(Async_Context *actx, String_Const_u8 data){
 Nasr_Direnv_Result *result = (Nasr_Direnv_Result*)calloc(1, sizeof(Nasr_Direnv_Result));
 if(result == 0){ return; }
 result->exit_code = -1;

 char err_path[] = "/tmp/4coder-direnv-XXXXXX";
 int fd = mkstemp(err_path);
 if(fd >= 0){ close(fd); }

 char command[8400];
 if(fd >= 0){
  snprintf(command, sizeof(command), "%s 2>'%s'", nasr_direnv.command, err_path);
 }
 else{
  snprintf(command, sizeof(command), "%s 2>/dev/null", nasr_direnv.command);
 }

 FILE *pipe = popen(command, "r");
 if(pipe != 0){
  result->out = nasr_direnv_read_all(pipe);
  int status = pclose(pipe);
  result->exit_code = (WIFEXITED(status) ? WEXITSTATUS(status) : -1);
 }
 if(fd >= 0){
  FILE *err = fopen(err_path, "r");
  if(err != 0){
   result->err = nasr_direnv_read_all(err);
   fclose(err);
  }
  unlink(err_path);
 }
 __atomic_store_n(&nasr_direnv.result, result, __ATOMIC_RELEASE);
}

//- NOTE(nasr): `direnv export json` is a flat object of "NAME": "value" or "NAME": null (unset)

struct Nasr_Direnv_Var{
 Nasr_Direnv_Var *next;
 char *name;
 char *value; // 0 = unset
};

function void
nasr_json_skip_ws(char **at){
 while(**at == ' ' || **at == '\n' || **at == '\r' || **at == '\t'){ *at += 1; }
}

function i32
nasr_json_hex4(char *s){
 i32 result = 0;
 for(i32 i = 0; i < 4; i += 1){
  char c = s[i];
  result <<= 4;
  if(c >= '0' && c <= '9'){ result |= c - '0'; }
  else if(c >= 'a' && c <= 'f'){ result |= c - 'a' + 10; }
  else if(c >= 'A' && c <= 'F'){ result |= c - 'A' + 10; }
  else{ return -1; }
 }
 return result;
}

// NOTE(nasr): decodes a json string starting at the opening quote; the decoded text is never longer
// than the encoded one, so it's written into an arena block of that size
function char*
nasr_json_string(Arena *arena, char **at){
 if(**at != '"'){ return 0; }
 *at += 1;
 char *start = *at;
 char *end = start;
 for(; *end != 0 && *end != '"'; end += 1){
  if(*end == '\\' && end[1] != 0){ end += 1; }
 }
 if(*end != '"'){ return 0; }

 char *out = push_array(arena, char, (end - start) + 1);
 char *o = out;
 char *s = start;
 while(s < end){
  if(*s != '\\'){ *o++ = *s++; continue; }
  s += 1;
  switch(*s){
   case '"':  *o++ = '"';  s += 1; break;
   case '\\': *o++ = '\\'; s += 1; break;
   case '/':  *o++ = '/';  s += 1; break;
   case 'b':  *o++ = '\b'; s += 1; break;
   case 'f':  *o++ = '\f'; s += 1; break;
   case 'n':  *o++ = '\n'; s += 1; break;
   case 'r':  *o++ = '\r'; s += 1; break;
   case 't':  *o++ = '\t'; s += 1; break;
   case 'u':{
    if(end - s < 5){ return 0; }
    i32 cp = nasr_json_hex4(s + 1);
    if(cp < 0){ return 0; }
    s += 5;
    if(cp >= 0xD800 && cp <= 0xDBFF && end - s >= 6 && s[0] == '\\' && s[1] == 'u'){
     i32 low = nasr_json_hex4(s + 2);
     if(low >= 0xDC00 && low <= 0xDFFF){
      cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
      s += 6;
     }
    }
    // a \uXXXX escape is 6 bytes, its utf-8 at most 4, so this stays inside the block
    if(cp < 0x80){ *o++ = (char)cp; }
    else if(cp < 0x800){ *o++ = (char)(0xC0 | (cp >> 6)); *o++ = (char)(0x80 | (cp & 0x3F)); }
    else if(cp < 0x10000){
     *o++ = (char)(0xE0 | (cp >> 12)); *o++ = (char)(0x80 | ((cp >> 6) & 0x3F)); *o++ = (char)(0x80 | (cp & 0x3F));
    }
    else{
     *o++ = (char)(0xF0 | (cp >> 18)); *o++ = (char)(0x80 | ((cp >> 12) & 0x3F));
     *o++ = (char)(0x80 | ((cp >> 6) & 0x3F)); *o++ = (char)(0x80 | (cp & 0x3F));
    }
   }break;
   default: return 0;
  }
 }
 *o = 0;
 *at = end + 1;
 return out;
}

// NOTE(nasr): parses the whole object first so a malformed export changes nothing
function b32
nasr_direnv_parse(Arena *arena, char *text, Nasr_Direnv_Var **out_first, i32 *out_count){
 *out_first = 0;
 *out_count = 0;
 char *at = text;
 nasr_json_skip_ws(&at);
 if(*at == 0){ return true; } // no output: nothing to change
 if(*at != '{'){ return false; }
 at += 1;

 Nasr_Direnv_Var *first = 0;
 Nasr_Direnv_Var *last = 0;
 i32 count = 0;
 nasr_json_skip_ws(&at);
 if(*at == '}'){ return true; }
 for(;;){
  nasr_json_skip_ws(&at);
  char *name = nasr_json_string(arena, &at);
  if(name == 0){ return false; }
  nasr_json_skip_ws(&at);
  if(*at != ':'){ return false; }
  at += 1;
  nasr_json_skip_ws(&at);
  char *value = 0;
  if(at[0] == 'n' && at[1] == 'u' && at[2] == 'l' && at[3] == 'l'){ at += 4; }
  else{
   value = nasr_json_string(arena, &at);
   if(value == 0){ return false; }
  }

  Nasr_Direnv_Var *var = push_array_zero(arena, Nasr_Direnv_Var, 1);
  var->name = name;
  var->value = value;
  if(last != 0){ last->next = var; } else{ first = var; }
  last = var;
  count += 1;

  nasr_json_skip_ws(&at);
  if(*at == ','){ at += 1; continue; }
  if(*at == '}'){ break; }
  return false;
 }
 *out_first = first;
 *out_count = count;
 return true;
}

// NOTE(nasr): last non-empty line of direnv's stderr, for the status message
function String_Const_u8
nasr_direnv_last_line(char *text){
 if(text == 0){ return SCu8(); }
 String_Const_u8 s = string_skip_chop_whitespace(SCu8(text));
 i64 nl = string_find_last(s, '\n');
 if(nl >= 0){ s = string_skip(s, nl + 1); }
 return s;
}

function void
nasr_direnv_message(Application_Links *app, String_Const_u8 message){
 Scratch_Block scratch(app);
 print_message(app, push_u8_stringf(scratch, "%.*s\n", string_expand(message)));
 vim_set_bottom_text(message);
}

function void
nasr_direnv_apply(Application_Links *app, Nasr_Direnv_Result *result){
 Scratch_Block scratch(app);
 String_Const_u8 last_line = nasr_direnv_last_line(result->err);

 if(result->err != 0 && string_find_first(SCu8(result->err), string_u8_litexpr("is blocked")) < (i64)cstring_length(result->err)){
  nasr_direnv_message(app, string_u8_litexpr("direnv: .envrc is blocked, run nasr_direnv_allow to approve it"));
 }
 else if(result->exit_code != 0){
  nasr_direnv_message(app, push_u8_stringf(scratch, "direnv: failed (%d) %.*s", result->exit_code, string_expand(last_line)));
 }
 else{
  Nasr_Direnv_Var *vars = 0;
  i32 count = 0;
  if(result->out == 0 || !nasr_direnv_parse(scratch, result->out, &vars, &count)){
   nasr_direnv_message(app, string_u8_litexpr("direnv: could not parse `direnv export json` output"));
  }
  else{
   for(Nasr_Direnv_Var *var = vars; var != 0; var = var->next){
    if(var->value != 0){ setenv(var->name, var->value, 1); }
    else{ unsetenv(var->name); }
   }
   if(count > 0){
    nasr_direnv_message(app, push_u8_stringf(scratch, "direnv: %d variables updated for %.*s",
                                             count, (i32)nasr_direnv.dir_size, nasr_direnv.dir));
   }
  }
 }
 nasr_direnv.active = (getenv("DIRENV_DIR") != 0);
}

function String_Const_u8
nasr_direnv_project_dir(Arena *arena){
 Variable_Handle prj_var = vars_read_key(vars_get_root(), vars_save_string_lit("prj_config"));
 return prj_path_from_project(arena, prj_var);
}

// NOTE(nasr): `cd '<dir>' && <tail>` with the dir single-quoted for /bin/sh
function b32
nasr_direnv_shell_command(char *out, i64 cap, String_Const_u8 dir, char *tail){
 i64 n = 0;
 char *head = "cd '";
 for(char *c = head; *c != 0; c += 1){ if(n + 1 >= cap){ return false; } out[n++] = *c; }
 for(i64 i = 0; i < (i64)dir.size; i += 1){
  if(dir.str[i] == '\''){
   char *esc = "'\\''";
   for(char *c = esc; *c != 0; c += 1){ if(n + 1 >= cap){ return false; } out[n++] = *c; }
  }
  else{
   if(n + 1 >= cap){ return false; }
   out[n++] = (char)dir.str[i];
  }
 }
 char *mid = "' && ";
 for(char *c = mid; *c != 0; c += 1){ if(n + 1 >= cap){ return false; } out[n++] = *c; }
 for(char *c = tail; *c != 0; c += 1){ if(n + 1 >= cap){ return false; } out[n++] = *c; }
 out[n] = 0;
 return true;
}

function void
nasr_direnv_tick(Application_Links *app){
 if(nasr_direnv.in_flight){
  Nasr_Direnv_Result *result = __atomic_exchange_n(&nasr_direnv.result, (Nasr_Direnv_Result*)0, __ATOMIC_ACQUIRE);
  if(result == 0){
   animate_in_n_milliseconds(app, 100); // keep ticking until the worker is done
   return;
  }
  nasr_direnv.in_flight = false;
  nasr_direnv_apply(app, result);
  free(result->out);
  free(result->err);
  free(result);
  return;
 }

 if(def_get_config_b32(vars_save_string_lit("nasr_disable_direnv"))){ return; }

 Scratch_Block scratch(app);
 String_Const_u8 dir = nasr_direnv_project_dir(scratch);
 if(dir.size == 0 || dir.size >= (i64)sizeof(nasr_direnv.dir)){ return; }
 b32 same_dir = string_match(dir, SCu8(nasr_direnv.dir, nasr_direnv.dir_size));
 if(same_dir && !nasr_direnv.force){ return; }
 nasr_direnv.force = false;

 // remembered before the export runs, so a failing .envrc isn't retried every frame
 block_copy(nasr_direnv.dir, dir.str, dir.size);
 nasr_direnv.dir_size = dir.size;

 if(!nasr_direnv_shell_command(nasr_direnv.command, sizeof(nasr_direnv.command), dir, "direnv export json")){ return; }
 nasr_direnv.in_flight = true;
 async_task_no_dep(&global_async_system, nasr_direnv_task, SCu8());
 animate_in_n_milliseconds(app, 100);
}

#else

function void
nasr_direnv_tick(Application_Links *app){}

#endif

CUSTOM_COMMAND_SIG(nasr_direnv_reload)
CUSTOM_DOC("Re-runs `direnv export json` in the project directory and applies it to 4coder's environment (e.g. after editing flake.nix or .envrc).")
{
#if OS_LINUX || OS_MAC
 nasr_direnv.force = true;
 animate_in_n_milliseconds(app, 0);
#endif
}

CUSTOM_COMMAND_SIG(nasr_direnv_allow)
CUSTOM_DOC("Runs `direnv allow` in the project directory to approve its .envrc, then reloads the environment.")
{
#if OS_LINUX || OS_MAC
 Scratch_Block scratch(app);
 String_Const_u8 dir = nasr_direnv_project_dir(scratch);
 if(dir.size == 0){
  nasr_direnv_message(app, string_u8_litexpr("direnv: no project loaded"));
  return;
 }
 char command[8192];
 if(!nasr_direnv_shell_command(command, sizeof(command), dir, "direnv allow >/dev/null 2>&1")){ return; }
 if(system(command) != 0){
  nasr_direnv_message(app, string_u8_litexpr("direnv: `direnv allow` failed (is there an .envrc in the project directory?)"));
  return;
 }
 nasr_direnv.force = true;
 animate_in_n_milliseconds(app, 0);
#endif
}
