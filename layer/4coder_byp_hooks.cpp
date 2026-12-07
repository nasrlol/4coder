DELTA_RULE_SIG(nasr_cubic_scroll_delta){
 Nasr_Scroll_State *state = (Nasr_Scroll_State*)data;
 if(is_new_target){ state->time_left = nasr_scroll_duration; }
 if(dt <= 0.f){ return V2f32(0.f, 0.f); }
 if(state->time_left <= dt){
  *state = {};
  return pending;
 }
 Vec2_f32 offset = V2f32(-pending.x, -pending.y);
 nasr_cubic_scroll_step(&offset.x, &state->velocity.x, state->time_left, dt);
 nasr_cubic_scroll_step(&offset.y, &state->velocity.y, state->time_left, dt);
 state->time_left -= dt;
 return pending + offset;
}

// NOTE(nasr): Casey-style layout: the editor on the left, *compilation* in a panel on the
// right. focus stays on the editor. a saved tab session restores its own layout over this.
function void
nasr_open_compilation_panel(Application_Links *app, View_ID editor_view){
 Buffer_ID comp = buffer_identifier_to_id_create_out_buffer(app, buffer_identifier(string_u8_litexpr("*compilation*")));
 View_ID comp_view = open_view(app, editor_view, ViewSplit_Right);
 if(comp_view == 0){ return; }
 new_view_settings(app, comp_view);
 view_set_buffer(app, comp_view, comp, 0);
 view_set_active(app, editor_view);
}

CUSTOM_COMMAND_SIG(startup)
CUSTOM_DOC("Responding to a startup event")
{
 ProfileScope(app, "byp startup");
 User_Input input = get_current_input(app);
 if(match_core_code(&input, CoreCode_Startup)){
 String_Const_u8_Array file_names = input.event.core.file_names;
 load_default_themes(app, true);

 print_message(app, string_u8_litexpr("Welcome to " VERSION "\n"));
 Scratch_Block scratch(app);

 Face_Description description = get_face_description(app, 0);
 load_config_and_apply(app, &global_config_arena, description.parameters.pt_size, description.parameters.hinting);
 {
 Variable_Handle duration = def_get_config_var(vars_save_string_lit("scroll_duration_ms"));
 if(!vars_is_nil(duration)){
 nasr_scroll_duration = vars_u64_from_var(app, duration)*0.001f;
 }
 }

 // open command line files
 Buffer_ID buffer = 0;
 String_Const_u8 hot_directory = push_hot_directory(app, scratch);
 for (i32 i = 0; i < file_names.count; i += 1){
 Temp_Memory_Block temp(scratch);
 String_Const_u8 input_name = file_names.vals[i];
 String_Const_u8 full_name = push_u8_stringf(scratch, "%S/%S", hot_directory, input_name);
 Buffer_ID new_buffer = create_buffer(app, full_name, BufferCreate_NeverNew|BufferCreate_MustAttachToFile);
 if (new_buffer == 0){
 new_buffer = create_buffer(app, input_name, 0);
 }
 if (new_buffer != 0 && buffer == 0){
 buffer = new_buffer;
 }
 }
 if (buffer == 0){
 buffer = buffer_identifier_to_id(app, buffer_identifier(string_u8_litexpr("*scratch*")));
 }

 View_ID view = get_active_view(app, Access_Always);
 new_view_settings(app, view);
 view_set_buffer(app, view, buffer, 0);
 vim_set_file_register(app, buffer);

 // NOTE/TODO: (BYP) This is a hack until buffer_peek has it's own View_ID (allows comp jump list)
 byp_get_or_open_build_panel(app); // Disabled to use regular build panel

 if(def_get_config_b32(vars_save_string_lit("startup_compilation_panel"))){
 nasr_open_compilation_panel(app, view);
 }

 if(def_get_config_b32(vars_save_string_lit("automatically_load_project"))){
 load_project(app);
 }

 // NOTE(nasr): tab bar + session restore, after the project so session_file resolves against it
 TAB_startup_inner(app, file_names.count > 0);
 }

 // NOTE(nasr): disable audio
 // def_audio_init();

 def_enable_virtual_whitespace = def_get_config_b32(vars_save_string_lit("enable_virtual_whitespace"));
 clear_all_layouts(app);

 Face_Description desc = get_global_face_description(app);
 desc.font.file_name = push_string_copy(&global_permanent_arena, desc.font.file_name);
 desc.parameters.pt_size -= 2;
 desc.parameters.bold = 1;
 desc.parameters.italic = 1;
 desc.parameters.hinting = 0;
 pending_annotation_face = desc;

 // NOTE(nasr): buffer peek starts collapsed to its title strip
 vim_nxt_filebar_offset = vim_cur_filebar_offset = nasr_vim_peek_collapsed_height(app);

 // NOTE(nasr): disabled fullscreen
 system_set_fullscreen(false);
 set_window_title(app, string_u8_litexpr("4coder - nasr"));

 byp_relative_numbers = 1;
 byp_show_hex_colors = 1;
 byp_show_scrollbars = 0;

 Scratch_Block theme_scratch(app);
 String_Const_u8 theme_name = def_get_config_string(theme_scratch, vars_save_string_lit("default_theme_name"));
 Color_Table *table = get_color_table_by_name(app, theme_name);
 if(table == 0){ table = get_color_table_by_name(app, string_u8_litexpr("theme-nasr-nord")); }
 if(table == 0){ table = &default_color_table; }
 target_color_table = byp_init_color_table(app);
 cached_color_table = byp_init_color_table(app);
 byp_copy_color_table(&target_color_table, *table);
 byp_copy_color_table(&cached_color_table, *table);
 active_color_table = cached_color_table;
 }

 function void
 byp_tick(Application_Links *app, Frame_Info frame_info){
 ProfileScope(app, "byp tick");
 code_index_update_tick(app);
 if(tick_all_fade_ranges(app, frame_info.animation_dt)){
 animate_in_n_milliseconds(app, 0);
 }

 vim_animate_filebar(app, frame_info);
 vim_animate_cursor(app, frame_info);
 fold_tick(app, frame_info);
 byp_tick_colors(app, frame_info);
 TAB_tick_inner(app, frame_info);
 nasr_direnv_tick(app);

 vim_advance_cursor_blink(frame_info);

 b32 enable_virtual_whitespace = def_get_config_b32(vars_save_string_lit("enable_virtual_whitespace"));
 if(enable_virtual_whitespace != def_enable_virtual_whitespace){
 def_enable_virtual_whitespace = enable_virtual_whitespace;
 clear_all_layouts(app);
 }
 }


 function Rect_f32_Pair
 byp_layout_left_margin(Application_Links *app, Buffer_ID buffer, Rect_f32 region, f32 digit_advance, b32 show_line_numbers){
 if(show_line_numbers){
  return byp_relative_numbers ? vim_line_number_margin(app, buffer, region, digit_advance) :
                                layout_line_number_margin(app, buffer, region, digit_advance);
 }
 Variable_Handle setting = def_get_config_var(vars_save_string_lit("left_text_margin_px"));
 f32 width = vars_is_nil(setting) ? digit_advance : (f32)vars_u64_from_var(app, setting);
 // Leave room for the first character even in a narrow split.
 return rect_split_left_right(region, Min(width, Max(0.f, rect_width(region) - digit_advance)));
 }

struct Byp_View_Layout{
 Rect_f32 background, file_bar, scrollbar, content_clip;
 Rect_f32 left_border, right_border, fps, gutter, text;
 Query_Bar *queries[32];
 Rect_f32 query_rects[32];
 i32 query_count;
 b64 show_file_bar, show_scrollbar;
 b32 show_numbers;
};

function Byp_View_Layout
byp_view_layout(Application_Links *app, View_ID view, Buffer_ID buffer, Face_ID face, Rect_f32 region){
 Byp_View_Layout layout = {};
 Face_Metrics metrics = get_face_metrics(app, face);
 Rect_f32 screen = global_get_screen_rectangle(app);
 layout.background = region;
 region.y1 = Min(region.y1, screen.y1 - 2.f*metrics.line_height - vim_cur_filebar_offset);
 if(vim_lister_view_id != 0 && vim_lister_view_id != view){
  layout.background.y1 = region.y1;
 }

 Query_Bar_Ptr_Array bars = {};
 bars.ptrs = layout.queries;
 if(get_active_query_bars(app, view, ArrayCount(layout.queries), &bars)){
  layout.query_count = bars.count;
  for(i32 i = 0; i < bars.count; ++i){
   Rect_f32_Pair pair = layout_query_bar_on_bot(region, metrics.line_height, 1);
   layout.query_rects[i] = pair.max;
   region = pair.min;
  }
 }
 view_get_setting(app, view, ViewSetting_ShowFileBar, &layout.show_file_bar);
 if(layout.show_file_bar){
  Rect_f32_Pair pair = layout_file_bar_on_top(region, metrics.line_height);
  layout.file_bar = pair.min;
  region = pair.max;
 }
 view_get_setting(app, view, ViewSetting_ShowScrollbar, &layout.show_scrollbar);
 layout.show_scrollbar = layout.show_scrollbar && byp_show_scrollbars;
 if(layout.show_scrollbar){
  Rect_f32_Pair pair = byp_layout_scrollbars(region, metrics.decimal_digit_advance);
  layout.scrollbar = pair.max;
  region = pair.min;
 }
 layout.content_clip = region;
 if(region.x0 > screen.x0){
  Variable_Handle setting = def_get_config_var(vars_save_string_lit("pane_left_border_px"));
  f32 width = vars_is_nil(setting) ? 2.f : (f32)vars_u64_from_var(app, setting);
  Rect_f32_Pair pair = rect_split_left_right(region, width);
  layout.left_border = pair.min;
  region = pair.max;
 }
 if(region.x1 < screen.x1){
  Variable_Handle setting = def_get_config_var(vars_save_string_lit("pane_right_border_px"));
  f32 width = vars_is_nil(setting) ? 2.f : (f32)vars_u64_from_var(app, setting);
  Rect_f32_Pair pair = rect_split_left_right_neg(region, width);
  layout.right_border = pair.max;
  region = pair.min;
 }
 region.y0 += 3.f;
 if(show_fps_hud){
  Rect_f32_Pair pair = layout_fps_hud_on_bottom(region, metrics.line_height);
  layout.fps = pair.max;
  region = pair.min;
 }
 layout.show_numbers = def_get_config_b32(vars_save_string_lit("show_line_number_margins"));
 Rect_f32_Pair margin = byp_layout_left_margin(app, buffer, region, metrics.decimal_digit_advance, layout.show_numbers);
 layout.gutter = margin.min;
 layout.text = margin.max;
 return layout;
}

 function void
 byp_render_caller(Application_Links *app, Frame_Info frame_info, View_ID view_id){
 ProfileScope(app, "byp render caller");
 Buffer_ID buffer = view_get_buffer(app, view_id, Access_Always);
 Face_ID face_id = get_face_id(app, 0);
 Rect_f32 view_rect = view_get_screen_rect(app, view_id);
 Byp_View_Layout layout = byp_view_layout(app, view_id, buffer, face_id, view_rect);
 Rect_f32 prev_clip = draw_set_clip(app, view_rect);
 draw_rectangle_fcolor(app, layout.background, 0.f, fcolor_id(defcolor_back));
 for(i32 i = 0; i < layout.query_count; ++i){
  nasr_draw_rect(app, layout.query_rects[i], 0.f, fcolor_resolve(fcolor_id(defcolor_back)));
  draw_query_bar(app, layout.queries[i], face_id, layout.query_rects[i]);
 }
 if(layout.show_file_bar){
  if(nasr_use_stock_filebar){
   draw_file_bar(app, view_id, buffer, face_id, layout.file_bar);
  }else{
   nasr_draw_file_bar(app, view_id, buffer, face_id, layout.file_bar);
  }
 }
 draw_set_clip(app, layout.content_clip);
 if(rect_width(layout.left_border) > 0.f){
  draw_rectangle_fcolor(app, layout.left_border, 0.f, fcolor_id(defcolor_margin));
 }
 if(rect_width(layout.right_border) > 0.f){
  draw_rectangle_fcolor(app, layout.right_border, 0.f, fcolor_id(defcolor_margin));
 }
 if(show_fps_hud){
  draw_fps_hud(app, frame_info, face_id, layout.fps);
  animate_in_n_milliseconds(app, 1000);
 }

 Buffer_Scroll scroll = view_get_buffer_scroll(app, view_id);
 Buffer_Point_Delta_Result delta = {};
 if(nasr_scroll_duration > 0.f){
 delta = delta_apply(app, view_id, frame_info.animation_dt, scroll);
 }else{
 delta.point = scroll.target;
 }
 if(!block_match_struct(&scroll.position, &delta.point)){
 Vec2_f32 d = view_point_difference(app, view_id, delta.point, scroll.position);
 vim_cur_cursor_pos -= d;
 vim_nxt_cursor_pos -= d;
 block_copy_struct(&scroll.position, &delta.point);
 view_set_buffer_scroll(app, view_id, scroll, SetBufferScroll_NoCursorChange);
 }
 if(delta.still_animating){ animate_in_n_milliseconds(app, 0); }
 Text_Layout_ID text_layout_id = text_layout_create(app, buffer, layout.text, scroll.position);

 if(layout.show_numbers){
 if(byp_relative_numbers)
 vim_draw_rel_line_number_margin(app, view_id, buffer, face_id, text_layout_id, layout.gutter);
 else
 vim_draw_line_number_margin(app, view_id, buffer, face_id, text_layout_id, layout.gutter);
 }else{
 draw_rectangle_fcolor(app, layout.gutter, 0.f, fcolor_id(defcolor_back));
 }

 if(layout.show_scrollbar){
 byp_draw_scrollbars(app, view_id, buffer, text_layout_id, layout.scrollbar);
 }

 byp_render_buffer(app, view_id, face_id, buffer, text_layout_id, layout.text, frame_info);

 text_layout_free(app, text_layout_id);
 draw_set_clip(app, prev_clip);
 }

 function Rect_f32
 byp_buffer_region(Application_Links *app, View_ID view_id, Rect_f32 region){
 ProfileScope(app, "byp buffer region");
 Buffer_ID buffer = view_get_buffer(app, view_id, Access_Always);
 return byp_view_layout(app, view_id, buffer, get_face_id(app, 0), region).text;
 }

 BUFFER_HOOK_SIG(byp_file_save){
 #if 1
 b32 auto_indent = def_get_config_b32(vars_save_string_lit("automatically_indent_text_on_save"));
 b32 is_virtual = def_get_config_b32(vars_save_string_lit("enable_virtual_whitespace"));
 // NOTE(BYP): With virtual whitespace the on-screen indent is computed, not stored, so
 // baking it into the file (reformat) flattens every line. Only touch indentation without it.
 if (auto_indent){
 auto_indent_buffer(app, buffer_id, buffer_range(app, buffer_id));
 }
 if (!is_virtual){
 byp_reformat_buffer(app, buffer_id);
 }
 b32 clear_blanks = def_get_config_b32(vars_save_string_lit("clear_blank_lines"));
 Clean_All_Lines_Mode mode = (clear_blanks ? CleanAllLinesMode_RemoveBlankLines : CleanAllLinesMode_LeaveBlankLines);
 clean_all_lines_buffer(app, buffer_id, mode);

 vim_file_save(app, buffer_id);

 // NOTE(nasr): the language is cached per buffer from its file name; forget it on save so a
 // save under another extension is picked up (recomputed lazily on the next lookup)
 {
 Managed_Scope scope = buffer_get_managed_scope(app, buffer_id);
 Nasr_Language *lang = scope_attachment(app, scope, buffer_nasr_language, Nasr_Language);
 if(lang != 0){ *lang = NasrLang_Unknown; }
 }

 Scratch_Block scratch(app);
 String_Const_u8 path = push_buffer_file_name(app, scratch, buffer_id);
 String_Const_u8 name = string_front_of_path(path);

 if (byp_is_theme(name)){
 Color_Table color_table = make_color_table(app, &global_theme_arena);
 Config *config = theme_parse__buffer(app, scratch, buffer_id, &global_theme_arena, &color_table);
 String_Const_u8 error_text = config_stringize_errors(app, scratch, config);
 comp_error(app, error_text);

 if (error_text.size > 0){
 print_message(app, error_text);
 printf_message(app, scratch, "There appears to be a problem parsing %S; no theme change applied\n", path);
 }
 else{
 print_message(app, string_u8_litexpr("Copied color theme\n"));
 byp_copy_color_table(&target_color_table, color_table);
 }
 }

 if (string_match(name, string_u8_litexpr("config.4coder"))){
 View_ID view = get_active_view(app, Access_Always);
 view_enqueue_command_function(app, view, reload_config);
 }

 if (string_match(name, string_u8_litexpr("project.4coder"))){
 View_ID view = get_active_view(app, Access_Always);
 view_enqueue_command_function(app, view, zbyp_reload_project);
 }

 #endif
 return 0;
 }

 BUFFER_HOOK_SIG(byp_begin_buffer){
 ProfileScope(app, "byp begin buffer");

 Scratch_Block scratch(app);

 b32 treat_as_code = false;
 String_Const_u8 file_name = push_buffer_file_name(app, scratch, buffer_id);
 if (file_name.size > 0){
 String_Const_u8 treat_as_code_string = def_get_config_string(scratch, vars_save_string_lit("treat_as_code"));
 String_Const_u8_Array extensions = parse_extension_line_to_extension_list(app, scratch, treat_as_code_string);
 String_Const_u8 ext = string_file_extension(file_name);
 for (i32 i = 0; i < extensions.count; ++i){
 if (string_match(ext, extensions.strings[i])){
 treat_as_code = true;
 break;
 }
 }
 }

 String_ID file_map_id = vars_save_string_lit("keys_file");
 String_ID code_map_id = vars_save_string_lit("keys_code");

 Command_Map_ID map_id = (treat_as_code)?(code_map_id):(file_map_id);
 Managed_Scope scope = buffer_get_managed_scope(app, buffer_id);
 Command_Map_ID *map_id_ptr = scope_attachment(app, scope, buffer_map_id, Command_Map_ID);
 *map_id_ptr = map_id;

 Line_Ending_Kind setting = guess_line_ending_kind_from_buffer(app, buffer_id);
 Line_Ending_Kind *eol_setting = scope_attachment(app, scope, buffer_eol_setting, Line_Ending_Kind);
 *eol_setting = setting;

 // NOTE(allen): Decide buffer settings
 b32 wrap_lines = true;
 b32 use_lexer = false;
 if (treat_as_code){
 wrap_lines = def_get_config_b32(vars_save_string_lit("enable_code_wrapping"));
 use_lexer = true;
 }

 String_Const_u8 buffer_name = push_buffer_base_name(app, scratch, buffer_id);
 if (buffer_name.size > 0 && buffer_name.str[0] == '*' && buffer_name.str[buffer_name.size - 1] == '*'){
 wrap_lines = def_get_config_b32(vars_save_string_lit("enable_output_wrapping"));
 }

 if (use_lexer){
 ProfileBlock(app, "begin buffer kick off lexer");
 Async_Task *lex_task_ptr = scope_attachment(app, scope, buffer_lex_task, Async_Task);
 *lex_task_ptr = async_task_no_dep(&global_async_system, do_full_lex_async, make_data_struct(&buffer_id));
 }

 {
 b32 *wrap_lines_ptr = scope_attachment(app, scope, buffer_wrap_lines, b32);
 *wrap_lines_ptr = wrap_lines;
 }

 fold_begin_buffer_inner(app, buffer_id);
 fold_set_layouts(app, buffer_id, use_lexer, treat_as_code);
 vim_begin_buffer_inner(app, buffer_id);
 return 0;
 }

 BUFFER_HOOK_SIG(byp_new_file){
 Scratch_Block scratch(app);
 String_Const_u8 file_name = push_buffer_base_name(app, scratch, buffer_id);
 if(string_match(string_postfix(file_name, 4), string_u8_litexpr(".bat"))){
 Buffer_Insertion insert = begin_buffer_insertion_at_buffered(app, buffer_id, 0, scratch, KB(16));
 insertf(&insert, "@echo off" "\n");
 end_buffer_insertion(&insert);
 return 0;
 }

 return 0;
}
