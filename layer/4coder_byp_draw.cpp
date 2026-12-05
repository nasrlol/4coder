// NOTE(nasr): which-function. Walk the scopes enclosing pos from the inside out; a scope is
// a function body if the last function note before its '{' runs forward to exactly that
// '{' (balanced parens, no ';' at depth 0 -- that would be a prototype, and any other
// '{' first means it belongs to something else).
function b32
nasr_note_body_is(Token_Array *tokens, i64 from, i64 open_pos){
 i64 i = token_index_from_pos(tokens, from);
 i32 depth = 0;
 for (i32 n = 0; i < tokens->count && n < 512; i += 1, n += 1){
  Token *t = tokens->tokens + i;
  if (t->pos < from){ continue; }
  if (t->pos >= open_pos){ return(t->pos == open_pos && depth == 0); }
  if (t->kind == TokenBaseKind_ParentheticalOpen){ depth += 1; }
  else if (t->kind == TokenBaseKind_ParentheticalClose){ depth -= 1; }
  else if (t->kind == TokenBaseKind_ScopeOpen){ return(false); }
  else if (depth == 0 && t->sub_kind == TokenCppKind_Semicolon){ return(false); }
 }
 return(false);
}

// NOTE(nasr): the search below scans every note in the file for each enclosing scope, and the
// file bar asks every frame for every view. The answer only changes when the cursor moves, the
// buffer is edited, or it is re-lexed / re-indexed, so cache it on exactly those (a few slots so
// two visible views don't evict each other).
struct Nasr_Which_Function_Cache{
 b32 used;
 Buffer_ID buffer;
 i64 pos;
 History_Record_Index history;
 Token *tokens;
 i64 token_count;
 Code_Index_File *file;
 Code_Index_Note **notes;
 i32 note_count;
 u64 size;
 u8 name[128];
};
global Nasr_Which_Function_Cache nasr_which_function_cache[4];
global i32 nasr_which_function_cache_next;

function String_Const_u8
nasr_which_function(Application_Links *app, Arena *arena, Buffer_ID buffer, i64 pos){
 String_Const_u8 result = {};
 Token_Array tokens = get_token_array_from_buffer(app, buffer);
 if (tokens.tokens == 0){ return(result); }
 History_Record_Index history = buffer_history_get_current_state_index(app, buffer);
 code_index_lock();
 Code_Index_File *file = code_index_get_file(buffer);
 if (file != 0){
  for (i32 i = 0; i < ArrayCount(nasr_which_function_cache); i += 1){
   Nasr_Which_Function_Cache *c = nasr_which_function_cache + i;
   if (c->used && c->buffer == buffer && c->pos == pos && c->history == history &&
       c->tokens == tokens.tokens && c->token_count == tokens.count && c->file == file &&
       c->notes == file->note_array.ptrs && c->note_count == file->note_array.count){
    code_index_unlock();
    return(push_string_copy(arena, SCu8(c->name, c->size)));
   }
  }
  for (Code_Index_Nest *nest = code_index_get_nest(file, pos); nest != 0; nest = nest->parent){
   if (nest->kind != CodeIndexNest_Scope){ continue; }
   Code_Index_Note *best = 0;
   for (i32 i = 0; i < file->note_array.count; i += 1){
    Code_Index_Note *note = file->note_array.ptrs[i];
    if (note->note_kind == CodeIndexNote_Function && note->pos.max <= nest->open.min &&
        (best == 0 || note->pos.min > best->pos.min)){
     best = note;
    }
   }
   if (best != 0 && nasr_note_body_is(&tokens, best->pos.max, nest->open.min)){
    result = push_string_copy(arena, best->text);
    break;
   }
  }
  // the file bar truncates past 40 chars, so keeping the first 128 is enough
  Nasr_Which_Function_Cache *c = nasr_which_function_cache + nasr_which_function_cache_next;
  nasr_which_function_cache_next = (nasr_which_function_cache_next + 1) % ArrayCount(nasr_which_function_cache);
  c->used = true;
  c->buffer = buffer;
  c->pos = pos;
  c->history = history;
  c->tokens = tokens.tokens;
  c->token_count = tokens.count;
  c->file = file;
  c->notes = file->note_array.ptrs;
  c->note_count = file->note_array.count;
  c->size = Min(result.size, sizeof(c->name));
  block_copy(c->name, result.str, c->size);
 }
 code_index_unlock();
 return(result);
}

// NOTE(nasr): emacs-style mode line
//   left:  **  name  (Rust)  Def@q
//   right: [function]  L12 C4  42%  lf
function void
nasr_draw_file_bar(Application_Links *app, View_ID view_id, Buffer_ID buffer, Face_ID face_id, Rect_f32 bar){
 Scratch_Block scratch(app);

 draw_rectangle_fcolor(app, bar, 0.f, fcolor_id(defcolor_bar));

 FColor base_color = fcolor_id(defcolor_base);
 FColor pop2_color = fcolor_id(defcolor_pop2);
 FColor func_color = fcolor_id(defcolor_function);

 Face_Metrics metrics = get_face_metrics(app, face_id);
 f32 char_wid = metrics.normal_advance;
 f32 text_y = bar.y0 + 5.f;
 b32 is_active = (view_id == get_active_view(app, Access_Always));

 i64 cursor_position = view_get_cursor_pos(app, view_id);
 Buffer_Cursor cursor = view_compute_cursor(app, view_id, seek_pos(cursor_position));

 f32 x = bar.x0 + 8.f;

 // NOTE(nasr): left side
 Fancy_Line left = {};
 {
  // emacs flags: "--" clean, "**" modified, "%%" read-only, "%*" read-only + modified
  Dirty_State dirty = buffer_get_dirty_state(app, buffer);
  b32 modified = HasFlag(dirty, DirtyState_UnsavedChanges);
  i64 read_only = 0;
  buffer_get_setting(app, buffer, BufferSetting_ReadOnly, &read_only);
  String_Const_u8 flags = string_u8_litexpr("--");
  if (read_only){
   flags = (modified ? string_u8_litexpr("%*") : string_u8_litexpr("%%"));
  }
  else if (modified){
   flags = string_u8_litexpr("**");
  }
  push_fancy_string(scratch, &left, (modified || read_only) ? pop2_color : base_color, flags);
  if (HasFlag(dirty, DirtyState_UnloadedChanges)){
   push_fancy_string(scratch, &left, pop2_color, string_u8_litexpr("!"));
  }
 }
 push_fancy_string(scratch, &left, base_color, string_u8_litexpr("  "));
 push_fancy_string(scratch, &left, base_color, push_buffer_unique_name(app, scratch, buffer));
 push_fancy_stringf(scratch, &left, base_color, "  (%.*s)", string_expand(nasr_language_name(nasr_buffer_language(app, buffer))));

 if (is_active){
  if (vim_state.macro_char){
   push_fancy_stringf(scratch, &left, pop2_color, "  Def@%c", vim_state.macro_char);
  }
  else if (global_keyboard_macro_is_recording){
   push_fancy_string(scratch, &left, pop2_color, string_u8_litexpr("  Def"));
  }
 }

 // NOTE(nasr): right side
 String_Const_u8 function_name = nasr_which_function(app, scratch, buffer, cursor_position);
 if (function_name.size > 40){
  function_name = push_stringf(scratch, "%.*s...", 37, function_name.str);
 }

 String_Const_u8 eol = {};
 {
  Managed_Scope scope = buffer_get_managed_scope(app, buffer);
  Line_Ending_Kind *eol_setting = scope_attachment(app, scope, buffer_eol_setting, Line_Ending_Kind);
  switch (*eol_setting){
   case LineEndingKind_Binary: { eol = string_u8_litexpr("bin");  }break;
   case LineEndingKind_LF:     { eol = string_u8_litexpr("lf");   }break;
   case LineEndingKind_CRLF:   { eol = string_u8_litexpr("crlf"); }break;
  }
 }

 String_Const_u8 percent = {};
 {
  i64 buffer_size = buffer_get_size(app, buffer);
  if (cursor_position == 0){ percent = string_u8_litexpr("Top"); }
  else if (cursor_position >= buffer_size){ percent = string_u8_litexpr("Bot"); }
  else{ percent = push_stringf(scratch, "%d%%", (i32)((100*cursor_position)/buffer_size)); }
 }

 f32 left_wid = get_fancy_line_width(app, face_id, &left);
 Fancy_Line right = {};
 for (i32 pass = 0; pass < 2; pass += 1){
  block_zero_struct(&right);
  if (pass == 0 && function_name.size > 0){
   push_fancy_stringf(scratch, &right, func_color, "[%.*s]  ", string_expand(function_name));
  }
  if (def_get_config_b32(vars_save_string_lit("nasr_disable_line_total"))){
   push_fancy_stringf(scratch, &right, base_color, "L%lld C%lld  %.*s  %.*s",
                      cursor.line, cursor.col, string_expand(percent), string_expand(eol));
  }
  else{
   push_fancy_stringf(scratch, &right, base_color, "L%lld/%lld C%lld  %.*s  %.*s",
                      cursor.line, buffer_get_line_count(app, buffer), cursor.col,
                      string_expand(percent), string_expand(eol));
  }
  // NOTE(nasr): drop the function name first when the view is too narrow
  f32 right_wid = get_fancy_line_width(app, face_id, &right);
  if (x + left_wid + 2.f*char_wid + right_wid <= bar.x1 - 8.f){ break; }
 }
 f32 right_wid = get_fancy_line_width(app, face_id, &right);

 draw_fancy_line(app, face_id, fcolor_zero(), &left, V2f32(x, text_y));
 draw_fancy_line(app, face_id, fcolor_zero(), &right, V2f32(Max(x + left_wid + 2.f*char_wid, bar.x1 - 8.f - right_wid), text_y));
}


 function void
 nasr_draw_tooltip_rect(Application_Links *app, Rect_f32 rect){
 draw_rectangle_fcolor(app, rect, 3.f, fcolor_id(defcolor_back));
 draw_rectangle_outline_fcolor(app, rect, 3.f, 2.f, fcolor_id(defcolor_ghost_character));
 }

 function Vec2_f32
 nasr_draw_pos_context_tokens(Application_Links *app, Face_ID face,
 String_Const_u8 backing_string,
 Token_Array tokens, b32 do_render,
 int highlight_arg, Vec2_f32 text_position,
 f32 max_x)
 {
 Scratch_Block scratch(app);
 Vec2_f32 starting_text_pos = text_position;
 Face_Metrics metrics = get_face_metrics(app, face);

 // NOTE(BYP): Everything before the function name (the token right before the first '(')
 // is the return type / qualifiers; draw it in a slightly shifted color.
 i64 name_token_idx = -1;
 for(i64 i = 0, last = -1; i < tokens.count; i += 1)
 {
 Token *t = tokens.tokens + i;
 if(t->kind == TokenBaseKind_ParentheticalOpen){ name_token_idx = last; break; }
 if(t->kind != TokenBaseKind_Whitespace){ last = i; }
 }
 ARGB_Color return_type_color = color_blend(finalize_color(defcolor_text_default, 0), 0.4f,
 finalize_color(defcolor_type, 0));

 Token_Iterator_Array it = token_iterator_pos(0, &tokens, 0);
 b32 found_first_open_paren = 0;
 for(int arg_idx = 0;;)
 {
 Token *token = token_it_read(&it);
 if(token == 0) { break; }

 if(token->kind == TokenBaseKind_Whitespace)
 {
 text_position.x += get_string_advance(app, face, string_u8_litexpr(" "));
 }
 else
 {
 ARGB_Color color = finalize_color(defcolor_text_default, 0);
 if(token - tokens.tokens < name_token_idx)
 {
 color = return_type_color;
 }
 if(token->kind == TokenBaseKind_StatementClose)
 {
 String_Const_u8 str = string_substring(backing_string, Ii64(token));
 if(found_first_open_paren && string_match(str, S8Lit(",")))
 {
 arg_idx += 1;
 }
 }
 else if(token->kind == TokenBaseKind_ParentheticalOpen)
 {
 found_first_open_paren = 1;
 }

 // NOTE(rjf): Highlight
 b32 highlight = 0;
 if(found_first_open_paren && arg_idx == highlight_arg &&
 (token->kind == TokenBaseKind_Identifier ||
 token->kind == TokenBaseKind_Operator ||
 token->kind == TokenBaseKind_Keyword))
 {
 color = finalize_color(defcolor_preproc, 0); // TODO: get a different color for this one
 highlight = 1;
 }

 Vec2_f32 start_pos = text_position;
 String_Const_u8 token_string = string_substring(backing_string,
 Ii64(token->pos, token->pos+token->size));
 f32 string_advance = get_string_advance(app, face, token_string);
 if(text_position.x + string_advance >= max_x)
 {
 text_position.x = starting_text_pos.x;
 text_position.y += metrics.line_height;
 }
 if(do_render)
 {
 draw_string(app, face, token_string, text_position, color);
 }
 text_position.x += string_advance;
 if(highlight)
 {
 if(do_render)
 {
 draw_rectangle(app, Rf32(start_pos.x, start_pos.y + metrics.line_height,
 text_position.x, start_pos.y + metrics.line_height + 2.f),
 1.f, color);
 }
 }
 }

 if(token_it_inc_all(&it) == 0)
 {
 break;
 }
 }
 return text_position;
 }

 function b32
 nasr_code_index_find_function_note(Application_Links *app, String_Const_u8 query, Buffer_ID *out_buffer, Range_i64 *out_pos){
 b32 found = false;
 code_index_lock();
 for(Buffer_ID b = get_buffer_next(app, 0, Access_Always);
 b != 0;
 b = get_buffer_next(app, b, Access_Always))
 {
 Code_Index_File *file = code_index_get_file(b);
 if(file != 0){
 foreach(i, file->note_array.count){
 Code_Index_Note *note = file->note_array.ptrs[i];
 if((note->note_kind == CodeIndexNote_Function || note->note_kind == CodeIndexNote_Macro) &&
 string_match(note->text, query))
 {
 *out_buffer = b;
 *out_pos = note->pos;
 found = true;
 goto done;
 }
 }
 }
 }
 done:;
 code_index_unlock();
 return found;
 }

 function void
 nasr_draw_pos_context_signature(Application_Links *app, Face_ID face, Face_Metrics metrics, f32 padding,
 Rect_f32 view_rect, Vec2_f32 *tooltip_position,
 Buffer_ID def_buffer, Range_i64 def_pos, i32 arg_idx)
 {
 Scratch_Block scratch(app);

 // NOTE: Find range of definition + params
 Range_i64 definition_range = def_pos;
 {
 Token_Array defbuffer_tokens = get_token_array_from_buffer(app, def_buffer);

 // NOTE(BYP): Walk backward from the name to pick up the return type / qualifiers,
 // stopping at whatever ended the previous declaration.
 {
 Token_Iterator_Array back_it = token_iterator_pos(0, &defbuffer_tokens, def_pos.min);
 for(i32 count = 0; count < 16 && token_it_dec_all(&back_it);)
 {
 Token *token = token_it_read(&back_it);
 if(token == 0){ break; }
 if(token->kind == TokenBaseKind_Whitespace){ continue; }
 if(token->kind == TokenBaseKind_Comment ||
 token->kind == TokenBaseKind_Preprocessor ||
 token->kind == TokenBaseKind_ScopeOpen ||
 token->kind == TokenBaseKind_ScopeClose ||
 token->kind == TokenBaseKind_StatementClose ||
 HasFlag(token->flags, TokenBaseFlag_PreprocessorBody))
 {
 break;
 }

 // NOTE(BYP): Leading specifiers aren't part of the signature; stop before them.
 local_persist String_Const_u8 specifiers[] =
 {
 S8Lit("function"), S8Lit("internal"), S8Lit("global"), S8Lit("static"),
 S8Lit("inline"), S8Lit("extern"), S8Lit("api"), S8Lit("CUSTOM_COMMAND_SIG"),
 };
 String_Const_u8 token_string = push_buffer_range(app, scratch, def_buffer, Ii64(token));
 b32 is_specifier = false;
 for(i32 s = 0; s < ArrayCount(specifiers); s += 1)
 {
 if(string_match(token_string, specifiers[s])){ is_specifier = true; break; }
 }
 if(is_specifier){ break; }

 definition_range.min = token->pos;
 count += 1;
 }
 }

 Token_Iterator_Array it = token_iterator_pos(0, &defbuffer_tokens, def_pos.min);
 i32 paren_nest = 0;
 for(;token_it_inc_all(&it);)
 {
 Token *token = token_it_read(&it);
 if(token)
 {
 if(token->kind == TokenBaseKind_ParentheticalOpen)
 {
 paren_nest += 1;
 }
 if(token->kind == TokenBaseKind_ParentheticalClose)
 {
 paren_nest -= 1;
 if(paren_nest == 0)
 {
 definition_range.max = token->pos + token->size;
 break;
 }
 }
 }
 }
 }

 String_Const_u8 definition_string = push_buffer_range(app, scratch, def_buffer, definition_range);
 Token_Array definition_tokens = token_array_from_text(app, scratch, definition_string);

 // NOTE: Calculate needed size for this tooltip.
 f32 max_x = view_rect.x1-view_rect.x0;
 Vec2_f32 end_draw_position = nasr_draw_pos_context_tokens(app, face, definition_string, definition_tokens,
 false, 0, V2f32(0, 0), max_x);
 Vec2_f32 needed_size =
 {
 (end_draw_position.y > 0) ? max_x : end_draw_position.x,
 end_draw_position.y,
 };

 Rect_f32 draw_rect =
 {
 tooltip_position->x,
 tooltip_position->y,
 tooltip_position->x + needed_size.x + 2*padding,
 tooltip_position->y + needed_size.y + metrics.line_height + 2*padding,
 };
 if(draw_rect.x1 > view_rect.x1)
 {
 f32 width = rect_width(draw_rect);
 draw_rect.x0 = (f32)(int)(view_rect.x1 - width);
 draw_rect.x1 = view_rect.x1;
 }
 if(draw_rect.y1 > view_rect.y1)
 {
 f32 height = rect_height(draw_rect);
 draw_rect.y0 = (f32)(int)(view_rect.y1 - height);
 draw_rect.y1 = view_rect.y1;
 }

 nasr_draw_tooltip_rect(app, draw_rect);

 // NOTE: Render tokens of definition
 Vec2_f32 text_position =
 {
 draw_rect.x0 + padding,
 draw_rect.y0 + padding,
 };
 nasr_draw_pos_context_tokens(app, face, definition_string, definition_tokens,
 true, arg_idx, text_position, view_rect.x1);

 tooltip_position->y += draw_rect.y1 - draw_rect.y0;
 }

 function void
 nasr_draw_pos_context_call(Application_Links *app, Face_ID face, Face_Metrics metrics, f32 padding,
 Rect_f32 view_rect, Vec2_f32 *tooltip_position,
 String_Const_u8 query, i32 arg_idx)
 {
 Buffer_ID def_buffer = 0;
 Range_i64 def_pos = {};
 if(!nasr_code_index_find_function_note(app, query, &def_buffer, &def_pos)){ return; }
 nasr_draw_pos_context_signature(app, face, metrics, padding, view_rect, tooltip_position,
 def_buffer, def_pos, arg_idx);
 }

 // NOTE(BYP): True when pos sits inside a `return ...;` statement.
 function b32
 nasr_pos_in_return_statement(Application_Links *app, Buffer_ID buffer, Token_Array *tokens, i64 pos)
 {
 Token_Iterator_Array it = token_iterator_pos(0, tokens, pos);
 for(i32 i = 0;; i += 1)
 {
 Token *token = token_it_read(&it);
 if(token == 0){ break; }
 if(token->kind == TokenBaseKind_ScopeOpen || token->kind == TokenBaseKind_ScopeClose)
 {
 break;
 }
 // NOTE(BYP): The `;` under the cursor still belongs to the statement.
 if(i > 0 && token->kind == TokenBaseKind_StatementClose &&
 buffer_get_char(app, buffer, token->pos) == ';')
 {
 break;
 }
 if(token->kind == TokenBaseKind_Keyword)
 {
 Scratch_Block scratch(app);
 String_Const_u8 str = push_buffer_range(app, scratch, buffer, Ii64(token));
 if(string_match(str, S8Lit("return"))){ return true; }
 }
 if(!token_it_dec_non_whitespace(&it)){ break; }
 }
 return false;
 }

 // NOTE(BYP): Finds the name token of the function whose body encloses pos, by walking
 // out through `{}` scopes until one is preceded by `name(...)`.
 function b32
 nasr_find_enclosing_function_name(Application_Links *app, Buffer_ID buffer, Token_Array *tokens,
 i64 pos, Range_i64 *out_name)
 {
 Range_i64 scope = {};
 for(;find_surrounding_nest(app, buffer, pos, FindNest_Scope, &scope); pos = scope.min)
 {
 Token_Iterator_Array it = token_iterator_pos(0, tokens, scope.min);
 if(!token_it_dec_non_whitespace(&it)){ continue; }

 // NOTE(BYP): Skip trailing qualifiers like `const`/`noexcept`.
 Token *token = token_it_read(&it);
 for(i32 skipped = 0; token && token->kind == TokenBaseKind_Keyword && skipped < 3; skipped += 1)
 {
 if(!token_it_dec_non_whitespace(&it)){ token = 0; break; }
 token = token_it_read(&it);
 }
 if(token == 0 || token->kind != TokenBaseKind_ParentheticalClose){ continue; }

 // NOTE(BYP): Match back to the opening paren of the parameter list.
 i32 paren_nest = 0;
 b32 matched = false;
 for(;;)
 {
 token = token_it_read(&it);
 if(token == 0){ break; }
 if(token->kind == TokenBaseKind_ParentheticalClose){ paren_nest += 1; }
 if(token->kind == TokenBaseKind_ParentheticalOpen)
 {
 paren_nest -= 1;
 if(paren_nest == 0){ matched = true; break; }
 }
 if(!token_it_dec_non_whitespace(&it)){ break; }
 }
 if(!matched || !token_it_dec_non_whitespace(&it)){ continue; }

 // NOTE(BYP): `if (...) {` etc. have a keyword here, so they're skipped.
 token = token_it_read(&it);
 if(token && token->kind == TokenBaseKind_Identifier)
 {
 *out_name = Ii64(token);
 return true;
 }
 }
 return false;
 }

 // NOTE(BYP): direct port of fleury's F4_CPP_PosContext, walking backward from the
 // cursor to find (nested) enclosing calls and which comma-separated argument the
 // cursor sits in, without going through a per-language dispatch table -- byp only
 // ever lexes/indexes C/C++ (see 4coder_default_hooks.cpp), so there's nothing to
 // dispatch on.
 function void
 nasr_draw_pos_context(Application_Links *app, View_ID view, Buffer_ID buffer,
 Text_Layout_ID text_layout_id, i64 pos)
 {
 if(def_get_config_b32(vars_save_string_lit("byp_disable_pos_context")))
 {
 return;
 }

 ProfileScope(app, "[BYP] Pos Context Rendering");
 Scratch_Block scratch(app);

 Token_Array tokens = get_token_array_from_buffer(app, buffer);
 if(tokens.tokens == 0){ return; }

 Rect_f32 view_rect = view_get_screen_rect(app, view);
 Face_ID face = byp_small_italic_face;
 Face_Metrics metrics = get_face_metrics(app, face);
 f32 padding = 4.f;

 Vec2_f32 tooltip_position =
 {
 global_cursor_rect.x0,
 global_cursor_rect.y1,
 };

 // NOTE(BYP): Inside `return ...;`, show the enclosing function's signature (for its return type).
 Range_i64 enclosing_name = {};
 if(nasr_pos_in_return_statement(app, buffer, &tokens, pos) &&
 nasr_find_enclosing_function_name(app, buffer, &tokens, pos, &enclosing_name))
 {
 nasr_draw_pos_context_signature(app, face, metrics, padding, view_rect, &tooltip_position,
 buffer, enclosing_name, -1);
 }

 Token_Iterator_Array it = token_iterator_pos(0, &tokens, pos);
 i32 paren_nest = 0;
 i32 arg_idx = 0;
 // NOTE(nasr): runs every frame, so the backwards walk is capped
 for(i32 i = 0, calls_found = 0; calls_found < 4 && i < 4096; i += 1)
 {
 Token *token = token_it_read(&it);
 if(token == 0){ break; }

 if(paren_nest == 0 && token->kind == TokenBaseKind_ParentheticalOpen)
 {
 // peek at the name on a copy: if it isn't an identifier (`foo((x|`), the outer `(`
 // still has to be visited by the normal step below
 Token_Iterator_Array peek = it;
 if(token_it_dec_non_whitespace(&peek))
 {
 Token *name = token_it_read(&peek);
 if(name && name->kind == TokenBaseKind_Identifier)
 {
 String_Const_u8 query = push_buffer_range(app, scratch, buffer, Ii64(name));
 nasr_draw_pos_context_call(app, face, metrics, padding, view_rect, &tooltip_position, query, arg_idx);
 calls_found += 1;
 it = peek;
 }
 }
 arg_idx = 0;
 }
 else if(token->kind == TokenBaseKind_ParentheticalOpen)
 {
 paren_nest -= 1;
 }
 else if(token->kind == TokenBaseKind_ParentheticalClose && i > 0)
 {
 paren_nest += 1;
 }
 else if(paren_nest == 0 && i > 0 && token->kind == TokenBaseKind_StatementClose &&
 buffer_get_char(app, buffer, token->pos) == ',')
 {
 arg_idx += 1;
 }

 if(!token_it_dec_non_whitespace(&it)){ break; }
 }
 }

 // TODO(BYP): param number underlining (account for variadic ...)
 function void
 byp_draw_function_preview_inner(Application_Links *app, Buffer_ID buffer, Range_f32 x_range, Range_i64 range, i64 pos, i32 count){
 Scratch_Block scratch(app);
 String_Const_u8 query = push_token_or_word_under_pos(app, scratch, buffer, range.min-1);

 Buffer_ID target_buffer = 0;
 Range_i64 target_range = {};
 if(!nasr_code_index_find_function_note(app, query, &target_buffer, &target_range)){ return; }

 target_range.max = vim_scan_bounce(app, target_buffer, target_range.max, Scan_Forward) + 1;

 Range_i64 sig_underline = target_range;

 String_Const_u8 sig = push_buffer_range(app, scratch, target_buffer, target_range);
 sig = string_condense_whitespace(scratch, sig);

 Face_Metrics metrics = get_face_metrics(app, byp_small_italic_face);
 f32 wid = 2.f;
 f32 pad = 2.f;
 Rect_f32 rect = {};
 rect.p0 = vim_cur_cursor_pos + V2f32(0, 2.f + count*(metrics.line_height + pad + 2.f*wid));
 rect.p1 = rect.p0 + V2f32(sig.size*metrics.space_advance, metrics.line_height);
 f32 x_offset = ((rect.x1 > x_range.max)*(rect.x1 - x_range.max) -
 (rect.x0 < x_range.min)*(rect.x0 - x_range.max));
 rect.x0 -= x_offset;
 rect.x1 -= x_offset;

 Rect_f32 underline = rect;
 underline.x0 += metrics.space_advance*(sig_underline.min - target_range.min);
 underline.x1 = underline.x0 + metrics.space_advance*(range_size(sig_underline));
 underline.y1 -= 1.f;
 underline.y0 = underline.y1 - 1.f;

 rect = rect_inner(rect, -pad);
 draw_rectangle_fcolor(app, rect, 3.f, fcolor_id(defcolor_back));
 rect.x0 -= pad;
 rect.x1 += pad;
 draw_rectangle_outline_fcolor(app, rect, 3.f, wid, fcolor_id(defcolor_ghost_character));
 //draw_rectangle_outline_fcolor(app, underline, 3.f, wid, fcolor_id(defcolor_ghost_character));
 draw_string(app, byp_small_italic_face, sig, rect.p0 + (pad + wid)*V2f32(1,1), fcolor_id(defcolor_ghost_character));
 }

 function void
 byp_draw_function_preview(Application_Links *app, Buffer_ID buffer, Range_f32 x_range, i64 pos){

 Token_Array token_array = get_token_array_from_buffer(app, buffer);
 if(token_array.tokens == 0){ return; }
 Token_Iterator_Array it = token_iterator_pos(0, &token_array, pos);
 Token *token = token_it_read(&it);

 if(token->kind == TokenBaseKind_ParentheticalOpen){ pos = token->pos + token->size; }
 else if(token_it_dec_all(&it)){
 token = token_it_read(&it);
 if(token->kind == TokenBaseKind_ParentheticalClose && pos == token->pos + token->size){
 pos = token->pos;
 }
 }

 Scratch_Block scratch(app);
 Range_i64_Array ranges = get_enclosure_ranges(app, scratch, buffer, pos, FindNest_Paren);
 i32 count = 0;
 foreach(i, ranges.count){
 Token_Iterator_Array cur_it = token_iterator_pos(0, &token_array, ranges.ranges[i].min-1);
 token = token_it_read(&cur_it);
 if(token->kind == TokenBaseKind_Identifier){
 byp_draw_function_preview_inner(app, buffer, x_range, ranges.ranges[i], pos, count++);
 }
 }
 }

 function void
 byp_hex_color_preview(Application_Links *app, Buffer_ID buffer_id, Text_Layout_ID text_layout_id){
 Scratch_Block scratch(app);
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 u8 *text = push_buffer_range(app, scratch, buffer_id, visible_range).str;
 foreach(i, range_size(visible_range)-9){
 if(text[i] != '0' || text[i+1] != 'x'){ continue; }
 i32 bad = -1;
 foreach(j, 8){
 char c = text[i+2+j];
 if(!('0' <= c && c <= '9' || 'a' <= c && c <= 'f' || 'A' <= c && c <= 'F')){ bad = j; break; }
 }
 // NOTE: the digit before the bad char can be the '0' of a new 0x, resume on it
 if(bad >= 0){ i += bad; continue; }
 Range_i64 hex_range = Ii64_size(i+visible_range.min, 10);
 u32 c = u32(string_to_integer(SCu8(text+i+2, 8), 16));
 f32 avg = (((c >> 16) & 0xFF) + ((c >> 8) & 0xFF) + (c & 0xFF))/3.f;

 u32 contrast = 0xFF000000 | (i32(avg > 110.f)-1);
 paint_text_color(app, text_layout_id, hex_range, contrast);
 Rect_f32 rect_left  = text_layout_character_on_screen(app, text_layout_id, hex_range.min);
 Rect_f32 rect_right = text_layout_character_on_screen(app, text_layout_id, hex_range.max-1);
 Rect_f32 rect = rect_union(rect_left, rect_right);
 rect = rect_inner(rect, -1.f);
 draw_rectangle(app, rect, 8.f, c);
 draw_rectangle_outline(app, rect_inner(rect, -2.f), 8.f, 2.1f, contrast);
 }
 }

 function Rect_f32_Pair
 byp_layout_scrollbars(Rect_f32 region, f32 digit_advance){ return rect_split_left_right_neg(region, 1.25f*digit_advance); }

 function void
 byp_draw_scrollbars(Application_Links *app, View_ID view, Buffer_ID buffer, Text_Layout_ID text_layout_id, Rect_f32 region){
 Rect_f32 prev_clip = draw_set_clip(app, region);
 f32 region_height = rect_height(region);
 u64 cursor_roundness_100 = def_get_config_u64(app, vars_save_string_lit("cursor_roundness"));
 f32 roundness = rect_width(region)*cursor_roundness_100*0.0075f;

 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 i64 line_count = buffer_get_line_count(app, buffer);
 f32 line_diff_y = clamp(5.f, region_height*(1.f/line_count), 10.f);

 i64 top_line    = get_line_number_from_pos(app, buffer, visible_range.min)-1;
 i64 bot_line    = get_line_number_from_pos(app, buffer, visible_range.max)-1;
 i64 cursor_line = get_line_number_from_pos(app, buffer, view_get_cursor_pos(app, view))-1;
 i64 mark_line   = get_line_number_from_pos(app, buffer, view_get_mark_pos(app, view))-1;

 draw_rectangle_fcolor(app, region, 0.f, fcolor_id(defcolor_highlight_cursor_line));
 {
 f32 top_y = region_height*(f32(top_line)/(line_count));
 f32 bot_y = region_height*(f32(bot_line)/(line_count));
 Rect_f32 rect = Rf32(region.x0, top_y, region.x1, bot_y);
 draw_rectangle_fcolor(app, rect, roundness, fcolor_id(defcolor_line_numbers_text));
 }

 {
 f32 top_y = region_height*(f32(cursor_line)/(line_count));
 f32 bot_y = top_y + 3.f*line_diff_y;
 Rect_f32 rect = Rf32(region.x0, top_y, region.x1, bot_y);
 draw_rectangle_fcolor(app, rect, roundness, fcolor_id(defcolor_cursor));
 }

 {
 f32 top_y = region_height*(f32(mark_line)/(line_count));
 f32 bot_y = top_y + 3.f*line_diff_y;
 Rect_f32 rect = Rf32(region.x0, top_y, region.x1, bot_y);
 draw_rectangle_fcolor(app, rect, roundness, fcolor_id(defcolor_mark));
 }
 draw_set_clip(app, prev_clip);
 }

// NOTE(nasr): the *compilation* error markers in buffer (none when use_error_highlight is off),
// so annotations can stay off lines that already show an error message
function Marker*
byp_compile_error_markers(Application_Links *app, Arena *arena, Buffer_ID buffer, i32 *out_count){
 *out_count = 0;
 Buffer_ID comp_buffer = get_buffer_by_name(app, string_u8_litexpr("*compilation*"), Access_Always);
 if(!comp_buffer || !def_get_config_b32(vars_save_string_lit("use_error_highlight"))){ return 0; }

 Managed_Scope scopes[2];
 scopes[0] = buffer_get_managed_scope(app, comp_buffer);
 scopes[1] = buffer_get_managed_scope(app, buffer);
 Managed_Scope scope = get_managed_scope_with_multiple_dependencies(app, scopes, 2);
 Managed_Object *markers_object = scope_attachment(app, scope, sticky_jump_marker_handle, Managed_Object);
 if(markers_object == 0){ return 0; }

 i32 count = managed_object_get_item_count(app, *markers_object);
 Marker *markers = push_array(arena, Marker, count);
 managed_object_load_data(app, *markers_object, 0, count, markers);
 *out_count = count;
 return markers;
}

function b32
byp_line_has_compile_error(Application_Links *app, Buffer_ID buffer, Marker *markers, i32 count, i64 line){
 for(i32 i = 0; i < count; i += 1){
  if(get_line_number_from_pos(app, buffer, markers[i].pos) == line){ return true; }
 }
 return false;
}

 function void
 draw_scope_range(Application_Links *app, View_ID view, Buffer_ID buffer, Text_Layout_ID text_layout_id, Range_i64 range, f32 x_off, f32 wid, FColor color){
 range.max -= 1;
 // exclude ifdef scopes
 u8 c0 = buffer_get_char(app, buffer, range.min);
 u8 c1 = buffer_get_char(app, buffer, range.max);
 if((c0 != '{' && c0 != '(') || (c1 != '}' && c1 != ')')){ return; }
 paint_text_color_pos(app, text_layout_id, range.min, color);
 paint_text_color_pos(app, text_layout_id, range.max, color);

 i64 line0 = get_line_number_from_pos(app, buffer, range.min);
 i64 line1 = get_line_number_from_pos(app, buffer, range.max);
 if(line0 == line1){ return; }

 Rect_f32 line_rect = vim_get_abs_block_rect(app, view, buffer, text_layout_id, range);
 line_rect.p0 -= V2f32(3.f, 4.f);
 Rect_f32 region = line_rect;
 region.x1 = region.x0 + x_off;

 Rect_f32 prev_clip = draw_set_clip(app, region);
 draw_set_clip(app, rect_intersect(region, prev_clip));

 draw_rectangle_outline_fcolor(app, line_rect, 1.5f*wid, wid, color);

 draw_set_clip(app, prev_clip);
 }

 function void
 byp_draw_scope_brackets(Application_Links *app, View_ID view, Buffer_ID buffer, Text_Layout_ID text_layout_id, Rect_f32 region, i64 pos){

 Token_Array token_array = get_token_array_from_buffer(app, buffer);
 if(token_array.tokens == 0){ return; }
 {
 Token_Iterator_Array it = token_iterator_pos(0, &token_array, pos);
 Token *token = token_it_read(&it);

 if(token != 0 && token->kind == TokenBaseKind_ScopeOpen){ pos = token->pos + token->size; }
 else if(token_it_dec_all(&it)){
 token = token_it_read(&it);
 if(token != 0 && token->kind == TokenBaseKind_ScopeClose && pos == token->pos + token->size){
 pos = token->pos;
 }
 }
 }

 Scratch_Block scratch(app);
 Range_i64_Array ranges = get_enclosure_ranges(app, scratch, buffer, pos, FindNest_Scope);
 //Range_i64_Array ranges = get_enclosure_ranges(app, scratch, buffer, pos, FindNest_Scope|FindNest_Paren);
 //Range_i64_Array ranges = get_enclosure_ranges(app, scratch, buffer, pos, RangeHighlightKind_CharacterHighlight);
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);

 region.x0 -= 3.f;
 Rect_f32 prev_clip = draw_set_clip(app, region);

 f32 wid = 2.f;
 f32 x_off = rect_width(text_layout_character_on_screen(app, text_layout_id, pos)) + 1.f;
 // NOTE(nasr): at top level there are no enclosing scopes and ranges[0] is unpushed scratch
 if(ranges.count > 0){
 draw_scope_range(app, view, buffer, text_layout_id, ranges.ranges[0], x_off, wid, fcolor_id(defcolor_preproc));
 }
 for(i32 i=1; i<ranges.count; i++){
 Range_i64 range = ranges.ranges[i];
 draw_scope_range(app, view, buffer, text_layout_id, range, x_off, wid, fcolor_id(defcolor_ghost_character));
 }
 draw_set_clip(app, prev_clip);

 i32 count = 0;
 Marker *markers = byp_compile_error_markers(app, scratch, buffer, &count);


 /// Basically just fleury end brace annotations
 for(i32 i=ranges.count-1; i >= 0; --i){
 Range_i64 range = ranges.ranges[i];

 i64 start_line_num = get_line_number_from_pos(app, buffer, range.start);
 i64 end_line_num   = get_line_number_from_pos(app, buffer, range.end);
 if(start_line_num == end_line_num || range.end >= visible_range.end){ continue; }

 if(byp_line_has_compile_error(app, buffer, markers, count, end_line_num)){ continue; }

 Token *start_token = 0;
 Token_Iterator_Array it = token_iterator_pos(0, &token_array, range.start-1);
 i32 token_count=0, paren_level=0;

 for(;;){
 Token *token = token_it_read(&it);
 if(token == 0){ break; }
 ++token_count;

 if(0){}
 else if(token->kind == TokenBaseKind_ParentheticalClose){ ++paren_level; }
 else if(token->kind == TokenBaseKind_ParentheticalOpen){  --paren_level; }

 if(paren_level == 0){
 if(token->kind == TokenBaseKind_ScopeClose ||
 (token->kind == TokenBaseKind_StatementClose && token->sub_kind != TokenCppKind_Colon))
 {
 break;
 }
 else if(token->kind == TokenBaseKind_Identifier ||
 token->kind == TokenBaseKind_Keyword ||
 token->kind == TokenBaseKind_Comment ||
 token->kind == byp_TokenKind_ControlFlow)
 {
 start_token = token;
 break;
 }
 }

 if(!token_it_dec_non_whitespace(&it)){ break; }
 }

 if(start_token){
 start_line_num = get_line_number_from_pos(app, buffer, start_token->pos);
 String_Const_u8 start_line_text = push_buffer_line(app, scratch, buffer, start_line_num);

 u64 whitespace_count = 0;
 foreach(j,start_line_text.size){
 if(start_line_text.str[j] > 32){ break; }
 ++whitespace_count;
 }
 start_line_text.str  += whitespace_count;
 start_line_text.size -= whitespace_count;
 start_line_text.size -= (start_line_text.str[start_line_text.size - 1] == 13);

 i64 last_char = get_line_end_pos(app, buffer, end_line_num)-1;
 Rect_f32 last_char_rect = text_layout_character_on_screen(app, text_layout_id, last_char);
 Vec2_f32 string_pos = V2f32(last_char_rect.x1, last_char_rect.y0);
 string_pos += V2f32(2, 4);

 draw_string(app, byp_small_italic_face, start_line_text, string_pos, fcolor_id(defcolor_ghost_character));
 }
 }
 }

 function void
 byp_draw_comments(Application_Links *app, Buffer_ID buffer, Text_Layout_ID text_layout_id, Token_Array *array, Rect_f32 rect){
 Scratch_Block scratch(app);

 b32 use_comment_keyword = def_get_config_b32(vars_save_string_lit("use_comment_keyword"));
 if (use_comment_keyword){
 Comment_Highlight_Pair pairs[] = {
 {string_u8_litexpr("NOTE"),  finalize_color(defcolor_comment_pop, 0)},
 {string_u8_litexpr("TODO"),  finalize_color(defcolor_comment_pop, 1)},
 {string_u8_litexpr("DEBUG"), finalize_color(defcolor_comment_pop, 1)},
 {string_u8_litexpr("ISSUE"), finalize_color(defcolor_comment_pop, 1)},
 {string_u8_litexpr("FIX"),   finalize_color(defcolor_comment_pop, 1)},
 };
 draw_comment_highlights(app, buffer, text_layout_id, array, pairs, ArrayCount(pairs));
 }

 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 i64 first_index = token_index_from_pos(array, visible_range.first);
 Token_Iterator_Array it = token_iterator_index(buffer, array, first_index);
 for (;;){
 Temp_Memory_Block temp(scratch);
 Token *token = token_it_read(&it);
 if (token->pos >= visible_range.one_past_last){ break; }
 String_Const_u8 tail = {};
 if (token_it_check_and_get_lexeme(app, scratch, &it, TokenBaseKind_Comment, &tail)){

 // - divider comments
 if (byp_is_divider(tail)){
 f32 y = text_layout_character_on_screen(app, text_layout_id, token->pos).y0;
 Rect_f32 dividor_line = Rf32(rect.x0, y - 1.f, rect.x1, y);
 draw_rectangle_fcolor(app, dividor_line, 0.f, fcolor_id(defcolor_comment));
 }

 // paint @annotations in comments
 for (i64 i = 0; i < token->size; i += 1){
 if (tail.str[i] != '@'){ continue; }
 Range_i64 range = Ii64(i, i+1);
 for (i64 j = i+1; j < token->size; j += 1){
 if (!character_is_alpha_numeric(tail.str[j])){ break; }
 range.max++;
 }

 if (range_size(range) > 1){
 paint_text_color(app, text_layout_id, range + token->pos, 0xFFFF0000);
 }
 }
 }
 if (!token_it_inc_non_whitespace(&it)){ break; }
 }
 }

// NOTE(nasr): preprocessor annotations. next to each #else / #elif / #endif, the line of the #if
// it belongs to, styled like the closing-brace annotations. Lines that already carry a comment
// (`#endif // FOO`) or a compile error are left alone.
function void
nasr_draw_pp_annotations(Application_Links *app, Buffer_ID buffer, Text_Layout_ID text_layout_id, Token_Array *array){
 if(def_get_config_b32(vars_save_string_lit("nasr_disable_pp_annotations"))){ return; }
 switch(nasr_buffer_language(app, buffer)){
  case NasrLang_C: case NasrLang_Cpp: case NasrLang_CHeader: case NasrLang_Glsl: case NasrLang_Hlsl: break;
  default: return;
 }
 ProfileScope(app, "[nasr] PP Annotations");

 Byp_If0_Cache *links = byp_pp_links(app, buffer, array);
 if(links->count == 0){ return; }

 Scratch_Block scratch(app);
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 i32 marker_count = 0;
 Marker *markers = byp_compile_error_markers(app, scratch, buffer, &marker_count);

 // links are in directive order: binary search for the first one on screen
 i32 lo = 0, hi = links->count;
 while(lo < hi){
  i32 mid = (lo + hi)/2;
  if(links->ranges[mid].max < visible_range.first){ lo = mid + 1; }
  else{ hi = mid; }
 }

 for(i32 i = lo; i < links->count; i += 1){
  Temp_Memory_Block temp(scratch);
  i64 opener_pos    = links->ranges[i].min;
  i64 directive_pos = links->ranges[i].max;
  if(directive_pos >= visible_range.one_past_last){ break; }

  i64 line = get_line_number_from_pos(app, buffer, directive_pos);
  if(byp_line_has_compile_error(app, buffer, markers, marker_count, line)){ continue; }

  i64 line_end = get_line_end_pos(app, buffer, line);
  b32 has_comment = false;
  for(i64 t = token_index_from_pos(array, directive_pos); t < array->count; t += 1){
   Token *token = array->tokens + t;
   if(token->pos >= line_end){ break; }
   if(token->kind == TokenBaseKind_Comment){ has_comment = true; break; }
  }
  if(has_comment){ continue; }

  i64 opener_line = get_line_number_from_pos(app, buffer, opener_pos);
  String_Const_u8 text = string_skip_chop_whitespace(push_buffer_line(app, scratch, buffer, opener_line));
  if(text.size == 0){ continue; }

  Rect_f32 last_char_rect = text_layout_character_on_screen(app, text_layout_id, line_end - 1);
  Vec2_f32 string_pos = V2f32(last_char_rect.x1, last_char_rect.y0) + V2f32(2, 4);
  draw_string(app, byp_small_italic_face, text, string_pos, fcolor_id(defcolor_ghost_character));
 }
}

 function void
 byp_draw_compile_errors(Application_Links *app, Buffer_ID buffer, Text_Layout_ID text_layout_id, Buffer_ID comp_buffer){
 Scratch_Block scratch(app);
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 ARGB_Color cl_error = fcolor_resolve(fcolor_id(defcolor_highlight_junk));

 i32 count = 0;
 Marker *markers = byp_compile_error_markers(app, scratch, buffer, &count);

 for (i32 i = 0; i < count; i += 1){
 i64 line_number = get_line_number_from_pos(app, buffer, markers[i].pos);
 Range_i64 line_range = get_line_pos_range(app, buffer, line_number);
 if (!range_overlap(visible_range, line_range)){ continue; }

 i64 comp_line_number = markers[i].line;
 String_Const_u8 comp_line_string = push_buffer_line(app, scratch, comp_buffer, comp_line_number);
 Parsed_Jump jump = parse_jump_location(comp_line_string);
 if (!jump.success){ continue; }

 i64 end_pos = get_line_end_pos(app, buffer, line_number)-1;
 Rect_f32 end_rect = text_layout_character_on_screen(app, text_layout_id, end_pos);

 // NOTE(nasr): squiggle under the line's text instead of filling the whole line
 {
  i64 start_pos = get_pos_past_lead_whitespace_from_line_number(app, buffer, line_number);
  Rect_f32 start_rect = text_layout_character_on_screen(app, text_layout_id, start_pos);
  f32 x0 = start_rect.x0;
  f32 x1 = Max(end_rect.x1, x0 + rect_width(start_rect));
  f32 base_y = start_rect.y1 - 3.f;
  local_const f32 wave[4] = { 0.f, 1.f, 2.f, 1.f };
  i32 step = 0;
  for(f32 x = x0; x < x1; x += 1.f, step += 1){
   f32 y = base_y - wave[(step/2) % 4];
   draw_rectangle(app, Rf32(x, y, x + 1.f, y + 1.f), 0.f, cl_error);
  }
 }
 Vec2_f32 p0 = V2f32(end_rect.x1 + 4.f, end_rect.y0 + 2.f);
 String_Const_u8 error_string = string_skip(comp_line_string, jump.colon_position + 2);

 draw_string(app, byp_small_italic_face, error_string, p0, cl_error);
 }
 }

 // NOTE(nasr): stock 4coder cursor/mark, but with the f4 trail interpolation from vim_draw
 function void
 nasr_draw_animated_stock_cursor(Application_Links *app, View_ID view_id, b32 is_active_view,
 Buffer_ID buffer, Text_Layout_ID text_layout_id,
 f32 roundness, f32 outline_thickness, Frame_Info frame_info){
 b32 has_highlight_range = draw_highlight_range(app, view_id, buffer, text_layout_id, roundness);
 if(has_highlight_range){ return; }

 i32 cursor_sub_id = default_cursor_sub_id();
 FColor cursor_color = fcolor_id(defcolor_cursor, cursor_sub_id);
 FColor mark_color   = fcolor_id(defcolor_mark);

 i64 cursor_pos = view_get_cursor_pos(app, view_id);
 i64 mark_pos   = view_get_mark_pos(app, view_id);

 if(!is_active_view){
 draw_character_wire_frame(app, text_layout_id, mark_pos, roundness, outline_thickness, mark_color);
 draw_character_wire_frame(app, text_layout_id, cursor_pos, roundness, outline_thickness, cursor_color);
 return;
 }

 Rect_f32 view_rect = view_get_screen_rect(app, view_id);
 Rect_f32 clip = draw_set_clip(app, view_rect);
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);

 Rect_f32 target_cursor = text_layout_character_on_screen(app, text_layout_id, cursor_pos);
 Rect_f32 target_mark   = text_layout_character_on_screen(app, text_layout_id, mark_pos);

 if(cursor_pos < visible_range.start || cursor_pos > visible_range.end){
 f32 width = target_cursor.x1 - target_cursor.x0;
 target_cursor.x0 = view_rect.x0;
 target_cursor.x1 = target_cursor.x0 + width;
 }
 if(mark_pos > visible_range.end){
 target_mark.x0 = 0;
 target_mark.y0 = view_rect.y1;
 target_mark.y1 = view_rect.y1;
 }
 if(mark_pos < visible_range.start || mark_pos > visible_range.end){
 f32 width = target_mark.x1 - target_mark.x0;
 target_mark.x0 = view_rect.x0;
 target_mark.x1 = target_mark.x0 + width;
 }

 Rect_f32 cursor_trail = DoTheCursorInterpolation(app, frame_info, &global_cursor_rect, &global_last_cursor_rect, target_cursor);
 Rect_f32 mark_trail   = DoTheCursorInterpolation(app, frame_info, &global_mark_rect,   &global_last_mark_rect,   target_mark);

 // trail + block at the real position
 draw_rectangle_fcolor(app, cursor_trail, roundness, cursor_color);
 draw_character_block(app, text_layout_id, cursor_pos, roundness, cursor_color);
 paint_text_color_pos(app, text_layout_id, cursor_pos, fcolor_id(defcolor_at_cursor));

 draw_rectangle_outline_fcolor(app, mark_trail, roundness, outline_thickness, mark_color);
 draw_character_wire_frame(app, text_layout_id, mark_pos, roundness, outline_thickness, mark_color);

 draw_set_clip(app, clip);
 }

 // NOTE(nasr): insert-mode ghost text: the rest of the word that Tab (nasr_complete) would
 // insert first: a struct member after `.`/`->` (4coder_nasr_member_complete.cpp), else a word, drawn faded after the cursor. it runs its own completion iterator so it never
 // disturbs Tab's state, and only rescans when the buffer, cursor or text changes.
 struct Nasr_Complete_Preview{
 Buffer_ID buffer;
 i64 pos;
 i64 size;
 History_Record_Index history;
 u8 suffix_space[128];
 String_Const_u8 suffix;
 };

 // NOTE(nasr): the word completer's first candidate is the match nearest the typed prefix
 // (get_complete_list_raw: up/down lists merged by range_distance), found by scanning the whole
 // buffer. Scan only +-R around the prefix instead: anything outside the window is more than
 // R - needle.size away, so an in-window match closer than that is exactly the full scan's
 // first result. Returns false when that can't be proven (caller falls back to the full scan).
 function b32
 nasr_nearest_word_completion(Application_Links *app, Arena *arena, Buffer_ID buffer,
                              Range_i64 needle_range, String_Const_u8 *out){
 Character_Predicate *pred = &character_predicate_alpha_numeric_underscore_utf8;
 i64 R = KB(64);
 i64 size = buffer_get_size(app, buffer);
 Range_i64 window = Ii64(Max(0, needle_range.min - R), Min(size, needle_range.max + R));
 b32 whole_buffer = (window.min == 0 && window.max == size);

 String_Const_u8 needle = push_buffer_range(app, arena, buffer, needle_range);
 String_Match_List up = buffer_find_all_matches(app, arena, buffer, 0, Ii64(window.min, needle_range.min),
                                                needle, pred, Scan_Backward);
 String_Match_List down = buffer_find_all_matches(app, arena, buffer, 0, Ii64(needle_range.max, window.max),
                                                  needle, pred, Scan_Forward);
 string_match_list_filter_flags(&up, complete_must, complete_must_not);
 string_match_list_filter_flags(&down, complete_must, complete_must_not);
 String_Match_List list = string_match_list_merge_nearest(&up, &down, needle_range);
 if(list.first == 0){ return false; }

 // strict, with a 1 byte margin: matches at the window edge may see the edge as a word boundary
 i64 dist = range_distance(list.first->range, needle_range);
 if(!whole_buffer && dist >= R - (i64)needle.size - 1){ return false; }

 Range_i64 word = right_enclose_alpha_numeric_underscore_utf8(app, buffer, list.first->range);
 *out = push_buffer_range(app, arena, buffer, word);
 return true;
 }

 function String_Const_u8
 nasr_complete_preview_suffix(Application_Links *app, Buffer_ID buffer, i64 pos){
 local_persist Nasr_Complete_Preview cache = {};
 local_persist Arena arena = {};
 local_persist Word_Complete_Iterator it = {};

 i64 size = buffer_get_size(app, buffer);
 History_Record_Index history = buffer_history_get_current_state_index(app, buffer);
 if(cache.buffer == buffer && cache.pos == pos && cache.size == size && cache.history == history){
 return cache.suffix;
 }
 cache.buffer = buffer;
 cache.pos = pos;
 cache.size = size;
 cache.history = history;
 cache.suffix = {};

 // only when nothing but whitespace follows on the line, so the ghost text never draws over
 // real characters (`foo| bar`)
 {
  Scratch_Block rest_scratch(app);
  String_Const_u8 rest = push_buffer_range(app, rest_scratch, buffer, Ii64(pos, get_line_end_pos_from_pos(app, buffer, pos)));
  for(u64 k = 0; k < rest.size; k += 1){
   if(!character_is_whitespace(rest.str[k])){ return cache.suffix; }
  }
 }
 if(arena.base_allocator == 0){ arena = make_arena_system(); }

 // struct members first: after `.` / `->` they're the only sensible completion
 String_Const_u8 word = {};
 u64 needle_size = 0;
 Scratch_Block scratch(app, &arena);
 Member_Complete members = member_complete_query(app, scratch, buffer, pos);
 if(members.resolved){
 if(members.match_count == 0){ return cache.suffix; }
 word = members.matches[0];
 needle_size = (u64)range_size(members.needle);
 // the preview slices the suffix after what was typed; if the case differs Tab would
 // rewrite the typed part too, which the ghost text can't show
 String_Const_u8 typed = push_buffer_range(app, scratch, buffer, members.needle);
 if(word.size < needle_size || !string_match(string_prefix(word, needle_size), typed)){ return cache.suffix; }
 }
 else{
 Range_i64 needle = get_word_complete_needle_range(app, buffer, pos);
 if(range_size(needle) < 2){ return cache.suffix; }
 needle_size = (u64)range_size(needle);
 // fast path: nearest match within a window around the cursor (provably the same first
 // result as the full scan); otherwise the full iterator, which also covers other buffers
 if(!nasr_nearest_word_completion(app, scratch, buffer, needle, &word)){
 if(it.already_used_table.allocator != 0){
 end_temp(it.arena_restore);
 table_free(&it.already_used_table);
 }
 block_zero_struct(&it);
 it.app = app;
 it.arena = &arena;
 word_complete_iter_init(buffer, needle, &it);
 word_complete_iter_next(&it);
 if(word_complete_iter_is_at_base_slot(&it)){ return cache.suffix; }
 word = word_complete_iter_read(&it);
 }
 }
 if(word.size <= needle_size){ return cache.suffix; }
 u64 count = Min(word.size - needle_size, sizeof(cache.suffix_space));
 block_copy(cache.suffix_space, word.str + needle_size, count);
 cache.suffix = SCu8(cache.suffix_space, count);
 return cache.suffix;
 }

 function void
 nasr_draw_complete_preview(Application_Links *app, View_ID view, Buffer_ID buffer, Face_ID face_id, Text_Layout_ID text_layout_id, i64 cursor_pos){
 if(vim_state.mode != VIM_Insert){ return; }
 // while cycling with Tab the word is already being completed, so stay out of the way
 Managed_Scope scope = view_get_managed_scope(app, view);
 Rewrite_Type *rewrite = scope_attachment(app, scope, view_rewrite_loc, Rewrite_Type);
 if(rewrite != 0 && *rewrite == Rewrite_WordComplete){ return; }

 String_Const_u8 suffix = nasr_complete_preview_suffix(app, buffer, cursor_pos);
 if(suffix.size == 0){ return; }
 Rect_f32 rect = text_layout_character_on_screen(app, text_layout_id, cursor_pos);
 draw_string(app, face_id, suffix, rect.p0, fcolor_id(defcolor_ghost_character));
 }

 function void
 byp_render_buffer(Application_Links *app, View_ID view_id, Face_ID face_id, Buffer_ID buffer, Text_Layout_ID text_layout_id, Rect_f32 rect, Frame_Info frame_info = {}){
 ProfileScope(app, "render buffer");
 b32 is_active_view = view_id == get_active_view(app, Access_Always);
 Rect_f32 prev_clip = draw_set_clip(app, rect);

 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);

 Face_Metrics metrics = get_face_metrics(app, face_id);
 u64 cursor_roundness_100 = def_get_config_u64(app, vars_save_string_lit("cursor_roundness"));
 f32 cursor_roundness = metrics.normal_advance*cursor_roundness_100*0.01f;
 f32 mark_thickness = (f32)def_get_config_u64(app, vars_save_string_lit("mark_thickness"));

 i64 cursor_pos = view_correct_cursor(app, view_id);
 view_correct_mark(app, view_id);

 b32 use_scope_highlight = def_get_config_b32(vars_save_string_lit("use_scope_highlight"));
 if(use_scope_highlight){
 Color_Array colors = finalize_color_array(defcolor_back_cycle);
 draw_scope_highlight(app, buffer, text_layout_id, cursor_pos, colors.vals, colors.count);
 }

 b32 highlight_line_at_cursor = def_get_config_b32(vars_save_string_lit("highlight_line_at_cursor"));
 if(highlight_line_at_cursor && is_active_view){
 i64 line_number = get_line_number_from_pos(app, buffer, cursor_pos);
 draw_line_highlight(app, text_layout_id, line_number, fcolor_id(defcolor_highlight_cursor_line));
 }

 if(is_active_view && byp_col_cursor.pos > 0){
 byp_col_cursor = buffer_compute_cursor(app, buffer, seek_line_col(byp_col_cursor.line, byp_col_cursor.col));

 i64 rel_pos = cursor_pos;
 Rect_f32 rel_rect = text_layout_character_on_screen(app, text_layout_id, rel_pos);

 i64 line = get_line_number_from_pos(app, buffer, rel_pos);
 Vec2_f32 col_rel = view_relative_xy_of_pos(app, view_id, line, byp_col_cursor.pos);
 Vec2_f32 rel_point = view_relative_xy_of_pos(app, view_id, line, rel_pos);
 Rect_f32 col_highlight_rect = {};
 col_highlight_rect.p0 = (rel_rect.p0 - rel_point) + col_rel;
 col_highlight_rect.p1 = (rel_rect.p1 - rel_point) + col_rel;
 col_highlight_rect.y0 = rect.y0;
 col_highlight_rect.y1 = rect.y1;

 draw_rectangle_fcolor(app, col_highlight_rect, 0.f, fcolor_id(defcolor_highlight_cursor_line));
 }

 Token_Array token_array = get_token_array_from_buffer(app, buffer);
 if(token_array.tokens == 0){
 paint_text_color_fcolor(app, text_layout_id, visible_range, fcolor_id(defcolor_text_default));
 }else{
 byp_draw_token_colors(app, view_id, buffer, text_layout_id);
 byp_draw_comments(app, buffer, text_layout_id, &token_array, rect);
 }

 b32 use_error_highlight = def_get_config_b32(vars_save_string_lit("use_error_highlight"));
 b32 use_jump_highlight  = def_get_config_b32(vars_save_string_lit("use_jump_highlight"));
 if(use_error_highlight || use_jump_highlight){
 Buffer_ID comp_buffer = get_buffer_by_name(app, string_u8_litexpr("*compilation*"), Access_Always);
 if(use_error_highlight && comp_buffer){
 byp_draw_compile_errors(app, buffer, text_layout_id, comp_buffer);
 }

 if(use_jump_highlight){
 Buffer_ID jump_buffer = get_locked_jump_buffer(app);
 if(jump_buffer != comp_buffer){
 draw_jump_highlights(app, buffer, text_layout_id, jump_buffer, fcolor_id(defcolor_highlight_white));
 }
 }
 }

 b32 use_paren_helper = def_get_config_b32(vars_save_string_lit("use_paren_helper"));
 if(use_paren_helper){
 Color_Array colors = finalize_color_array(defcolor_text_cycle);
 draw_paren_highlight(app, buffer, text_layout_id, cursor_pos, colors.vals, colors.count);
 }

 byp_draw_scope_brackets(app, view_id, buffer, text_layout_id, rect, cursor_pos);
 if(token_array.tokens != 0){
 nasr_draw_pp_annotations(app, buffer, text_layout_id, &token_array);
 }

 b64 show_whitespace = false;
 view_get_setting(app, view_id, ViewSetting_ShowWhitespace, &show_whitespace);
 if(show_whitespace){
 if(token_array.tokens == 0){
 draw_whitespace_highlight(app, buffer, text_layout_id, cursor_roundness);
 }else{
 draw_whitespace_highlight(app, text_layout_id, &token_array, cursor_roundness);
 }
 }

 if(byp_show_hex_colors){
 byp_hex_color_preview(app, buffer, text_layout_id);
 }

 // note(nasr): no selection highlight in visual mode, the cursor + mark colors show it
 #if 0
 if(is_active_view && vim_state.mode == VIM_Visual){
 vim_draw_visual_mode(app, view_id, buffer, face_id, text_layout_id);
 }
 #endif

 fold_draw(app, buffer, text_layout_id);

 vim_draw_search_highlight(app, view_id, buffer, text_layout_id, cursor_roundness);

 switch(fcoder_mode){
 case FCoderMode_Original:
 if(def_get_config_b32(vars_save_string_lit("use_stock_cursor"))){
 nasr_draw_animated_stock_cursor(app, view_id, is_active_view, buffer, text_layout_id, cursor_roundness, mark_thickness, frame_info);
 }else{
 vim_draw_cursor(app, view_id, is_active_view, buffer, text_layout_id, cursor_roundness, mark_thickness, frame_info);
 }
 // NOTE(nasr): selection bar + off-screen mark annotation, visual mode only: in normal mode
 // the mark is just wherever the last selection started
 if(is_active_view && vim_state.mode == VIM_Visual &&
    get_line_number_from_pos(app, buffer, view_get_cursor_pos(app, view_id)) !=
    get_line_number_from_pos(app, buffer, view_get_mark_pos(app, view_id))){
  if(!def_get_config_b32(vars_save_string_lit("nasr_disable_selection_bar"))){
   F4_HighlightCursorMarkRange(app, view_id, text_layout_id, rect);
  }
  if(!def_get_config_b32(vars_save_string_lit("nasr_disable_mark_annotation"))){
   F4_RenderMarkAnnotation(app, view_id, buffer, text_layout_id, rect, byp_small_italic_face);
  }
 }
 break;
 case FCoderMode_NotepadLike:
 draw_notepad_style_cursor_highlight(app, view_id, buffer, text_layout_id, cursor_roundness); break;
 }

 paint_fade_ranges(app, text_layout_id, buffer);
 draw_text_layout_default(app, text_layout_id);
 nasr_draw_jump_labels(app, view_id, text_layout_id, face_id);

 vim_draw_after_text(app, view_id, is_active_view, buffer, text_layout_id, cursor_roundness, mark_thickness, frame_info);
 if(is_active_view){
 nasr_draw_complete_preview(app, view_id, buffer, face_id, text_layout_id, cursor_pos);
 byp_draw_function_preview(app, buffer, If32(rect.x0, rect.x1), cursor_pos);
 nasr_draw_pos_context(app, view_id, buffer, text_layout_id, cursor_pos);
 }

 draw_set_clip(app, prev_clip);
}
