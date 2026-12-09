#if !defined(META_PASS)
#define command_id(c) (fcoder_metacmd_ID_##c)
#define command_metadata(c) (&fcoder_metacmd_table[command_id(c)])
#define command_metadata_by_id(id) (&fcoder_metacmd_table[id])
#define command_one_past_last_id 336
#if defined(CUSTOM_COMMAND_SIG)
#define PROC_LINKS(x,y) x
#else
#define PROC_LINKS(x,y) y
#endif
#if defined(CUSTOM_COMMAND_SIG)
CUSTOM_COMMAND_SIG(allow_mouse);
CUSTOM_COMMAND_SIG(auto_indent_line_at_cursor);
CUSTOM_COMMAND_SIG(auto_indent_range);
CUSTOM_COMMAND_SIG(auto_indent_whole_file);
CUSTOM_COMMAND_SIG(b);
CUSTOM_COMMAND_SIG(backspace_alpha_numeric_boundary);
CUSTOM_COMMAND_SIG(backspace_char);
CUSTOM_COMMAND_SIG(basic_change_active_panel);
CUSTOM_COMMAND_SIG(begin_clipboard_collection_mode);
CUSTOM_COMMAND_SIG(build_in_build_panel);
CUSTOM_COMMAND_SIG(build_project);
CUSTOM_COMMAND_SIG(build_search);
CUSTOM_COMMAND_SIG(center_view);
CUSTOM_COMMAND_SIG(change_active_panel);
CUSTOM_COMMAND_SIG(change_active_panel_backwards);
CUSTOM_COMMAND_SIG(change_to_build_panel);
CUSTOM_COMMAND_SIG(clean_all_lines);
CUSTOM_COMMAND_SIG(clean_trailing_whitespace);
CUSTOM_COMMAND_SIG(clear_all_themes);
CUSTOM_COMMAND_SIG(clear_clipboard);
CUSTOM_COMMAND_SIG(clear_jumps);
CUSTOM_COMMAND_SIG(click_set_cursor);
CUSTOM_COMMAND_SIG(click_set_cursor_and_mark);
CUSTOM_COMMAND_SIG(click_set_cursor_if_lbutton);
CUSTOM_COMMAND_SIG(click_set_mark);
CUSTOM_COMMAND_SIG(clipboard_record_clip);
CUSTOM_COMMAND_SIG(close_all_buffers);
CUSTOM_COMMAND_SIG(close_all_code);
CUSTOM_COMMAND_SIG(close_build_panel);
CUSTOM_COMMAND_SIG(close_panel);
CUSTOM_COMMAND_SIG(command_documentation);
CUSTOM_COMMAND_SIG(command_lister);
CUSTOM_COMMAND_SIG(comment_line);
CUSTOM_COMMAND_SIG(comment_line_toggle);
CUSTOM_COMMAND_SIG(copy);
CUSTOM_COMMAND_SIG(cursor_mark_swap);
CUSTOM_COMMAND_SIG(custom_api_documentation);
CUSTOM_COMMAND_SIG(cut);
CUSTOM_COMMAND_SIG(decrease_face_size);
CUSTOM_COMMAND_SIG(default_file_externally_modified);
CUSTOM_COMMAND_SIG(default_startup);
CUSTOM_COMMAND_SIG(default_try_exit);
CUSTOM_COMMAND_SIG(default_view_input_handler);
CUSTOM_COMMAND_SIG(delete_alpha_numeric_boundary);
CUSTOM_COMMAND_SIG(delete_char);
CUSTOM_COMMAND_SIG(delete_current_scope);
CUSTOM_COMMAND_SIG(delete_file_query);
CUSTOM_COMMAND_SIG(delete_line);
CUSTOM_COMMAND_SIG(delete_range);
CUSTOM_COMMAND_SIG(display_key_codes);
CUSTOM_COMMAND_SIG(display_text_input);
CUSTOM_COMMAND_SIG(double_backspace);
CUSTOM_COMMAND_SIG(duplicate_line);
CUSTOM_COMMAND_SIG(e);
CUSTOM_COMMAND_SIG(execute_any_cli);
CUSTOM_COMMAND_SIG(execute_cli_with_output_buffer);
CUSTOM_COMMAND_SIG(execute_previous_cli);
CUSTOM_COMMAND_SIG(exit_4coder);
CUSTOM_COMMAND_SIG(explorer);
CUSTOM_COMMAND_SIG(f4_switch_syntax_option);
CUSTOM_COMMAND_SIG(find_divider_down);
CUSTOM_COMMAND_SIG(find_divider_up);
CUSTOM_COMMAND_SIG(fold_clear);
CUSTOM_COMMAND_SIG(fold_pop_cursor);
CUSTOM_COMMAND_SIG(fold_range);
CUSTOM_COMMAND_SIG(fold_toggle_cursor);
CUSTOM_COMMAND_SIG(format_all_buffers);
CUSTOM_COMMAND_SIG(go_to_user_directory);
CUSTOM_COMMAND_SIG(goto_beginning_of_file);
CUSTOM_COMMAND_SIG(goto_end_of_file);
CUSTOM_COMMAND_SIG(goto_first_jump);
CUSTOM_COMMAND_SIG(goto_first_jump_same_panel_sticky);
CUSTOM_COMMAND_SIG(goto_jump_at_cursor);
CUSTOM_COMMAND_SIG(goto_jump_at_cursor_same_panel);
CUSTOM_COMMAND_SIG(goto_line);
CUSTOM_COMMAND_SIG(goto_next_jump);
CUSTOM_COMMAND_SIG(goto_next_jump_no_skips);
CUSTOM_COMMAND_SIG(goto_prev_jump);
CUSTOM_COMMAND_SIG(goto_prev_jump_no_skips);
CUSTOM_COMMAND_SIG(hide_filebar);
CUSTOM_COMMAND_SIG(hide_scrollbar);
CUSTOM_COMMAND_SIG(hms_demo_tutorial);
CUSTOM_COMMAND_SIG(if0_off);
CUSTOM_COMMAND_SIG(if_read_only_goto_position);
CUSTOM_COMMAND_SIG(if_read_only_goto_position_same_panel);
CUSTOM_COMMAND_SIG(increase_face_size);
CUSTOM_COMMAND_SIG(interactive_kill_buffer);
CUSTOM_COMMAND_SIG(interactive_new);
CUSTOM_COMMAND_SIG(interactive_open);
CUSTOM_COMMAND_SIG(interactive_open_or_new);
CUSTOM_COMMAND_SIG(interactive_switch_buffer);
CUSTOM_COMMAND_SIG(jump_to_definition);
CUSTOM_COMMAND_SIG(jump_to_definition_at_cursor);
CUSTOM_COMMAND_SIG(jump_to_last_point);
CUSTOM_COMMAND_SIG(jumps);
CUSTOM_COMMAND_SIG(keyboard_macro_finish_recording);
CUSTOM_COMMAND_SIG(keyboard_macro_replay);
CUSTOM_COMMAND_SIG(keyboard_macro_start_recording);
CUSTOM_COMMAND_SIG(kill_buffer);
CUSTOM_COMMAND_SIG(kill_tutorial);
CUSTOM_COMMAND_SIG(left_adjust_view);
CUSTOM_COMMAND_SIG(list_all_functions_all_buffers);
CUSTOM_COMMAND_SIG(list_all_functions_all_buffers_lister);
CUSTOM_COMMAND_SIG(list_all_functions_current_buffer);
CUSTOM_COMMAND_SIG(list_all_functions_current_buffer_lister);
CUSTOM_COMMAND_SIG(list_all_locations);
CUSTOM_COMMAND_SIG(list_all_locations_case_insensitive);
CUSTOM_COMMAND_SIG(list_all_locations_of_identifier);
CUSTOM_COMMAND_SIG(list_all_locations_of_identifier_case_insensitive);
CUSTOM_COMMAND_SIG(list_all_locations_of_selection);
CUSTOM_COMMAND_SIG(list_all_locations_of_selection_case_insensitive);
CUSTOM_COMMAND_SIG(list_all_locations_of_type_definition);
CUSTOM_COMMAND_SIG(list_all_locations_of_type_definition_of_identifier);
CUSTOM_COMMAND_SIG(list_all_substring_locations);
CUSTOM_COMMAND_SIG(list_all_substring_locations_case_insensitive);
CUSTOM_COMMAND_SIG(load_project);
CUSTOM_COMMAND_SIG(load_theme_current_buffer);
CUSTOM_COMMAND_SIG(load_themes_default_folder);
CUSTOM_COMMAND_SIG(load_themes_hot_directory);
CUSTOM_COMMAND_SIG(make_directory_query);
CUSTOM_COMMAND_SIG(miblo_decrement_basic);
CUSTOM_COMMAND_SIG(miblo_decrement_time_stamp);
CUSTOM_COMMAND_SIG(miblo_decrement_time_stamp_minute);
CUSTOM_COMMAND_SIG(miblo_increment_basic);
CUSTOM_COMMAND_SIG(miblo_increment_time_stamp);
CUSTOM_COMMAND_SIG(miblo_increment_time_stamp_minute);
CUSTOM_COMMAND_SIG(mouse_wheel_change_face_size);
CUSTOM_COMMAND_SIG(mouse_wheel_scroll);
CUSTOM_COMMAND_SIG(move_down);
CUSTOM_COMMAND_SIG(move_down_10);
CUSTOM_COMMAND_SIG(move_down_textual);
CUSTOM_COMMAND_SIG(move_down_to_blank_line);
CUSTOM_COMMAND_SIG(move_down_to_blank_line_end);
CUSTOM_COMMAND_SIG(move_down_to_blank_line_skip_whitespace);
CUSTOM_COMMAND_SIG(move_left);
CUSTOM_COMMAND_SIG(move_left_alpha_numeric_boundary);
CUSTOM_COMMAND_SIG(move_left_alpha_numeric_or_camel_boundary);
CUSTOM_COMMAND_SIG(move_left_token_boundary);
CUSTOM_COMMAND_SIG(move_left_whitespace_boundary);
CUSTOM_COMMAND_SIG(move_left_whitespace_or_token_boundary);
CUSTOM_COMMAND_SIG(move_line_down);
CUSTOM_COMMAND_SIG(move_line_up);
CUSTOM_COMMAND_SIG(move_right);
CUSTOM_COMMAND_SIG(move_right_alpha_numeric_boundary);
CUSTOM_COMMAND_SIG(move_right_alpha_numeric_or_camel_boundary);
CUSTOM_COMMAND_SIG(move_right_token_boundary);
CUSTOM_COMMAND_SIG(move_right_whitespace_boundary);
CUSTOM_COMMAND_SIG(move_right_whitespace_or_token_boundary);
CUSTOM_COMMAND_SIG(move_up);
CUSTOM_COMMAND_SIG(move_up_10);
CUSTOM_COMMAND_SIG(move_up_to_blank_line);
CUSTOM_COMMAND_SIG(move_up_to_blank_line_end);
CUSTOM_COMMAND_SIG(move_up_to_blank_line_skip_whitespace);
CUSTOM_COMMAND_SIG(multi_paste);
CUSTOM_COMMAND_SIG(multi_paste_interactive);
CUSTOM_COMMAND_SIG(multi_paste_interactive_quick);
CUSTOM_COMMAND_SIG(nasr_build_project_or_search);
CUSTOM_COMMAND_SIG(nasr_close_other_panels);
CUSTOM_COMMAND_SIG(nasr_complete);
CUSTOM_COMMAND_SIG(nasr_direnv_allow);
CUSTOM_COMMAND_SIG(nasr_direnv_reload);
CUSTOM_COMMAND_SIG(nasr_goto);
CUSTOM_COMMAND_SIG(nasr_jump_2char);
CUSTOM_COMMAND_SIG(nasr_jump_line);
CUSTOM_COMMAND_SIG(nasr_open_config);
CUSTOM_COMMAND_SIG(nasr_toggle_stock_filebar);
CUSTOM_COMMAND_SIG(newline_auto_close_brace);
CUSTOM_COMMAND_SIG(no_op);
CUSTOM_COMMAND_SIG(open_all_code);
CUSTOM_COMMAND_SIG(open_all_code_recursive);
CUSTOM_COMMAND_SIG(open_file_in_quotes);
CUSTOM_COMMAND_SIG(open_in_other);
CUSTOM_COMMAND_SIG(open_long_braces);
CUSTOM_COMMAND_SIG(open_long_braces_break);
CUSTOM_COMMAND_SIG(open_long_braces_semicolon);
CUSTOM_COMMAND_SIG(open_matching_file_cpp);
CUSTOM_COMMAND_SIG(open_panel_hsplit);
CUSTOM_COMMAND_SIG(open_panel_vsplit);
CUSTOM_COMMAND_SIG(open_peek_in_view);
CUSTOM_COMMAND_SIG(page_down);
CUSTOM_COMMAND_SIG(page_up);
CUSTOM_COMMAND_SIG(paste);
CUSTOM_COMMAND_SIG(paste_and_indent);
CUSTOM_COMMAND_SIG(paste_next);
CUSTOM_COMMAND_SIG(paste_next_and_indent);
CUSTOM_COMMAND_SIG(place_in_scope);
CUSTOM_COMMAND_SIG(play_with_a_counter);
CUSTOM_COMMAND_SIG(profile_clear);
CUSTOM_COMMAND_SIG(profile_disable);
CUSTOM_COMMAND_SIG(profile_enable);
CUSTOM_COMMAND_SIG(profile_inspect);
CUSTOM_COMMAND_SIG(project_command_F1);
CUSTOM_COMMAND_SIG(project_command_F10);
CUSTOM_COMMAND_SIG(project_command_F11);
CUSTOM_COMMAND_SIG(project_command_F12);
CUSTOM_COMMAND_SIG(project_command_F13);
CUSTOM_COMMAND_SIG(project_command_F14);
CUSTOM_COMMAND_SIG(project_command_F15);
CUSTOM_COMMAND_SIG(project_command_F16);
CUSTOM_COMMAND_SIG(project_command_F2);
CUSTOM_COMMAND_SIG(project_command_F3);
CUSTOM_COMMAND_SIG(project_command_F4);
CUSTOM_COMMAND_SIG(project_command_F5);
CUSTOM_COMMAND_SIG(project_command_F6);
CUSTOM_COMMAND_SIG(project_command_F7);
CUSTOM_COMMAND_SIG(project_command_F8);
CUSTOM_COMMAND_SIG(project_command_F9);
CUSTOM_COMMAND_SIG(project_command_lister);
CUSTOM_COMMAND_SIG(project_fkey_command);
CUSTOM_COMMAND_SIG(project_go_to_root_directory);
CUSTOM_COMMAND_SIG(project_reprint);
CUSTOM_COMMAND_SIG(q);
CUSTOM_COMMAND_SIG(q_force);
CUSTOM_COMMAND_SIG(qa);
CUSTOM_COMMAND_SIG(qk);
CUSTOM_COMMAND_SIG(query_replace);
CUSTOM_COMMAND_SIG(query_replace_identifier);
CUSTOM_COMMAND_SIG(query_replace_selection);
CUSTOM_COMMAND_SIG(quick_swap_buffer);
CUSTOM_COMMAND_SIG(redo);
CUSTOM_COMMAND_SIG(redo_all_buffers);
CUSTOM_COMMAND_SIG(reg);
CUSTOM_COMMAND_SIG(reload_config);
CUSTOM_COMMAND_SIG(rename_file_query);
CUSTOM_COMMAND_SIG(reopen);
CUSTOM_COMMAND_SIG(reopen_all_buffers);
CUSTOM_COMMAND_SIG(replace_in_all_buffers);
CUSTOM_COMMAND_SIG(replace_in_buffer);
CUSTOM_COMMAND_SIG(replace_in_range);
CUSTOM_COMMAND_SIG(reset_face_size);
CUSTOM_COMMAND_SIG(reverse_search);
CUSTOM_COMMAND_SIG(reverse_search_identifier);
CUSTOM_COMMAND_SIG(right_adjust_view);
CUSTOM_COMMAND_SIG(s);
CUSTOM_COMMAND_SIG(save);
CUSTOM_COMMAND_SIG(save_all_dirty_buffers);
CUSTOM_COMMAND_SIG(save_to_query);
CUSTOM_COMMAND_SIG(search);
CUSTOM_COMMAND_SIG(search_identifier);
CUSTOM_COMMAND_SIG(seek_beginning_of_line);
CUSTOM_COMMAND_SIG(seek_beginning_of_textual_line);
CUSTOM_COMMAND_SIG(seek_end_of_line);
CUSTOM_COMMAND_SIG(seek_end_of_textual_line);
CUSTOM_COMMAND_SIG(select_all);
CUSTOM_COMMAND_SIG(select_next_scope_absolute);
CUSTOM_COMMAND_SIG(select_next_scope_after_current);
CUSTOM_COMMAND_SIG(select_prev_scope_absolute);
CUSTOM_COMMAND_SIG(select_prev_top_most_scope);
CUSTOM_COMMAND_SIG(select_surrounding_scope);
CUSTOM_COMMAND_SIG(select_surrounding_scope_maximal);
CUSTOM_COMMAND_SIG(set_eol_mode_from_contents);
CUSTOM_COMMAND_SIG(set_eol_mode_to_binary);
CUSTOM_COMMAND_SIG(set_eol_mode_to_crlf);
CUSTOM_COMMAND_SIG(set_eol_mode_to_lf);
CUSTOM_COMMAND_SIG(set_face_size);
CUSTOM_COMMAND_SIG(set_face_size_this_buffer);
CUSTOM_COMMAND_SIG(set_mark);
CUSTOM_COMMAND_SIG(set_mode_to_notepad_like);
CUSTOM_COMMAND_SIG(set_mode_to_original);
CUSTOM_COMMAND_SIG(setup_build_bat);
CUSTOM_COMMAND_SIG(setup_build_bat_and_sh);
CUSTOM_COMMAND_SIG(setup_build_sh);
CUSTOM_COMMAND_SIG(setup_new_project);
CUSTOM_COMMAND_SIG(show_filebar);
CUSTOM_COMMAND_SIG(show_scrollbar);
CUSTOM_COMMAND_SIG(show_the_log_graph);
CUSTOM_COMMAND_SIG(snipe_backward_whitespace_or_token_boundary);
CUSTOM_COMMAND_SIG(snipe_forward_whitespace_or_token_boundary);
CUSTOM_COMMAND_SIG(snippet_lister);
CUSTOM_COMMAND_SIG(sp);
CUSTOM_COMMAND_SIG(startup);
CUSTOM_COMMAND_SIG(string_repeat);
CUSTOM_COMMAND_SIG(suppress_mouse);
CUSTOM_COMMAND_SIG(swap_panels);
CUSTOM_COMMAND_SIG(tab_close);
CUSTOM_COMMAND_SIG(tab_new);
CUSTOM_COMMAND_SIG(tab_next);
CUSTOM_COMMAND_SIG(tab_prev);
CUSTOM_COMMAND_SIG(tab_session_save);
CUSTOM_COMMAND_SIG(theme_lister);
CUSTOM_COMMAND_SIG(to_lowercase);
CUSTOM_COMMAND_SIG(to_uppercase);
CUSTOM_COMMAND_SIG(toggle_column_ruler);
CUSTOM_COMMAND_SIG(toggle_filebar);
CUSTOM_COMMAND_SIG(toggle_fps_meter);
CUSTOM_COMMAND_SIG(toggle_fullscreen);
CUSTOM_COMMAND_SIG(toggle_highlight_enclosing_scopes);
CUSTOM_COMMAND_SIG(toggle_highlight_line_at_cursor);
CUSTOM_COMMAND_SIG(toggle_line_numbers);
CUSTOM_COMMAND_SIG(toggle_line_wrap);
CUSTOM_COMMAND_SIG(toggle_mouse);
CUSTOM_COMMAND_SIG(toggle_paren_matching_helper);
CUSTOM_COMMAND_SIG(toggle_relative_numbers);
CUSTOM_COMMAND_SIG(toggle_scrollbars);
CUSTOM_COMMAND_SIG(toggle_show_hex_colors);
CUSTOM_COMMAND_SIG(toggle_show_whitespace);
CUSTOM_COMMAND_SIG(toggle_virtual_whitespace);
CUSTOM_COMMAND_SIG(trim_leading_ws);
CUSTOM_COMMAND_SIG(try_exit);
CUSTOM_COMMAND_SIG(tutorial_maximize);
CUSTOM_COMMAND_SIG(tutorial_minimize);
CUSTOM_COMMAND_SIG(uncomment_line);
CUSTOM_COMMAND_SIG(undo);
CUSTOM_COMMAND_SIG(undo_all_buffers);
CUSTOM_COMMAND_SIG(view_buffer_other_panel);
CUSTOM_COMMAND_SIG(view_jump_list_with_lister);
CUSTOM_COMMAND_SIG(vim_command_mode);
CUSTOM_COMMAND_SIG(vim_dec_buffer_peek);
CUSTOM_COMMAND_SIG(vim_inc_buffer_peek);
CUSTOM_COMMAND_SIG(vim_interactive_open_or_new);
CUSTOM_COMMAND_SIG(vim_jump_lister);
CUSTOM_COMMAND_SIG(vim_list_all_functions_current_buffer_lister);
CUSTOM_COMMAND_SIG(vim_mouse_wheel_scroll);
CUSTOM_COMMAND_SIG(vim_proj_cmd_lister);
CUSTOM_COMMAND_SIG(vim_scoll_buffer_peek_down);
CUSTOM_COMMAND_SIG(vim_scoll_buffer_peek_up);
CUSTOM_COMMAND_SIG(vim_switch_lister);
CUSTOM_COMMAND_SIG(vim_toggle_relative_line_num);
CUSTOM_COMMAND_SIG(vim_toggle_show_buffer_peek);
CUSTOM_COMMAND_SIG(vim_view_input_handler);
CUSTOM_COMMAND_SIG(vs);
CUSTOM_COMMAND_SIG(w);
CUSTOM_COMMAND_SIG(word_complete);
CUSTOM_COMMAND_SIG(word_complete_drop_down);
CUSTOM_COMMAND_SIG(wq);
CUSTOM_COMMAND_SIG(wqa);
CUSTOM_COMMAND_SIG(write_block);
CUSTOM_COMMAND_SIG(write_hack);
CUSTOM_COMMAND_SIG(write_note);
CUSTOM_COMMAND_SIG(write_space);
CUSTOM_COMMAND_SIG(write_text_and_auto_indent);
CUSTOM_COMMAND_SIG(write_text_input);
CUSTOM_COMMAND_SIG(write_todo);
CUSTOM_COMMAND_SIG(write_underscore);
CUSTOM_COMMAND_SIG(write_zero_struct);
CUSTOM_COMMAND_SIG(zbyp_reload_project);
#endif
struct Command_Metadata{
PROC_LINKS(Custom_Command_Function, void) *proc;
b32 is_ui;
char *name;
i32 name_len;
char *description;
i32 description_len;
char *source_name;
i32 source_name_len;
i32 line_number;
};
static Command_Metadata fcoder_metacmd_table[336] = {
{ PROC_LINKS(allow_mouse, 0), false, "allow_mouse", 11, "Shows the mouse and causes all mouse input to be processed normally.", 68, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 481 },
{ PROC_LINKS(auto_indent_line_at_cursor, 0), false, "auto_indent_line_at_cursor", 26, "Auto-indents the line on which the cursor sits.", 47, "/opt/4coder/layer/custom/4coder_auto_indent.cpp", 47, 420 },
{ PROC_LINKS(auto_indent_range, 0), false, "auto_indent_range", 17, "Auto-indents the range between the cursor and the mark.", 55, "/opt/4coder/layer/custom/4coder_auto_indent.cpp", 47, 430 },
{ PROC_LINKS(auto_indent_whole_file, 0), false, "auto_indent_whole_file", 22, "Audo-indents the entire current buffer.", 39, "/opt/4coder/layer/custom/4coder_auto_indent.cpp", 47, 411 },
{ PROC_LINKS(b, 0), false, "b", 1, "Vim: Switch buffer", 18, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 891 },
{ PROC_LINKS(backspace_alpha_numeric_boundary, 0), false, "backspace_alpha_numeric_boundary", 32, "Delete characters between the cursor position and the first alphanumeric boundary to the left.", 94, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 151 },
{ PROC_LINKS(backspace_char, 0), false, "backspace_char", 14, "Deletes the character to the left of the cursor.", 48, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 91 },
{ PROC_LINKS(basic_change_active_panel, 0), false, "basic_change_active_panel", 25, "Change the currently active panel, moving to the panel with the next highest view_id.  Will not skipe the build panel if it is open.", 132, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 665 },
{ PROC_LINKS(begin_clipboard_collection_mode, 0), true, "begin_clipboard_collection_mode", 31, "Allows the user to copy multiple strings from other applications before switching to 4coder and pasting them all.", 113, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 75 },
{ PROC_LINKS(build_in_build_panel, 0), false, "build_in_build_panel", 20, "Looks for a build.bat, build.sh, or makefile in the current and parent directories.  Runs the first that it finds and prints the output to *compilation*.  Puts the *compilation* buffer in a panel at the footer of the current view.", 230, "/opt/4coder/layer/custom/4coder_build_commands.cpp", 50, 166 },
{ PROC_LINKS(build_project, 0), false, "build_project", 13, "Compiles project", 16, "/opt/4coder/layer/4coder_byp_build.cpp", 38, 180 },
{ PROC_LINKS(build_search, 0), false, "build_search", 12, "Looks for a build.bat, build.sh, or makefile in the current and parent directories.  Runs the first that it finds and prints the output to *compilation*.", 153, "/opt/4coder/layer/custom/4coder_build_commands.cpp", 50, 120 },
{ PROC_LINKS(center_view, 0), false, "center_view", 11, "Centers the view vertically on the line on which the cursor sits.", 65, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 194 },
{ PROC_LINKS(change_active_panel, 0), false, "change_active_panel", 19, "Change the currently active panel, moving to the panel with the next highest view_id.", 85, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 356 },
{ PROC_LINKS(change_active_panel_backwards, 0), false, "change_active_panel_backwards", 29, "Change the currently active panel, moving to the panel with the next lowest view_id.", 84, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 362 },
{ PROC_LINKS(change_to_build_panel, 0), false, "change_to_build_panel", 21, "If the special build panel is open, makes the build panel the active panel.", 75, "/opt/4coder/layer/custom/4coder_build_commands.cpp", 50, 189 },
{ PROC_LINKS(clean_all_lines, 0), false, "clean_all_lines", 15, "Removes trailing whitespace from all lines and removes all blank lines in the current buffer.", 93, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 645 },
{ PROC_LINKS(clean_trailing_whitespace, 0), false, "clean_trailing_whitespace", 25, "Removes trailing whitespace from all lines in the current buffer.", 65, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 654 },
{ PROC_LINKS(clear_all_themes, 0), false, "clear_all_themes", 16, "Clear the theme list", 20, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 572 },
{ PROC_LINKS(clear_clipboard, 0), false, "clear_clipboard", 15, "Clears older clipboard entries and keeps the current clip.", 58, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 247 },
{ PROC_LINKS(clear_jumps, 0), false, "clear_jumps", 11, "Clears jump buffer", 18, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 22 },
{ PROC_LINKS(click_set_cursor, 0), false, "click_set_cursor", 16, "Sets the cursor position to the mouse position.", 47, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 232 },
{ PROC_LINKS(click_set_cursor_and_mark, 0), false, "click_set_cursor_and_mark", 25, "Sets the cursor position and mark to the mouse position.", 56, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 222 },
{ PROC_LINKS(click_set_cursor_if_lbutton, 0), false, "click_set_cursor_if_lbutton", 27, "If the mouse left button is pressed, sets the cursor position to the mouse position.", 84, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 242 },
{ PROC_LINKS(click_set_mark, 0), false, "click_set_mark", 14, "Sets the mark position to the mouse position.", 45, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 255 },
{ PROC_LINKS(clipboard_record_clip, 0), false, "clipboard_record_clip", 21, "In response to a new clipboard contents events, saves the new clip onto the clipboard history", 93, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 16 },
{ PROC_LINKS(close_all_buffers, 0), false, "close_all_buffers", 17, "Closes every buffer except *special* ones. Unsaved changes are discarded without asking.", 88, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 28 },
{ PROC_LINKS(close_all_code, 0), false, "close_all_code", 14, "Closes any buffer with a filename ending with an extension configured to be recognized as a code file type.", 107, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 819 },
{ PROC_LINKS(close_build_panel, 0), false, "close_build_panel", 17, "If the special build panel is open, closes it.", 46, "/opt/4coder/layer/custom/4coder_build_commands.cpp", 50, 183 },
{ PROC_LINKS(close_panel, 0), false, "close_panel", 11, "Closes the currently active panel if it is not the only panel open.", 67, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 673 },
{ PROC_LINKS(command_documentation, 0), true, "command_documentation", 21, "Prompts the user to select a command then loads a doc buffer for that item", 74, "/opt/4coder/layer/custom/4coder_docs.cpp", 40, 187 },
{ PROC_LINKS(command_lister, 0), true, "command_lister", 14, "Opens an interactive list of all registered commands.", 53, "/opt/4coder/layer/custom/4coder_lists.cpp", 41, 750 },
{ PROC_LINKS(comment_line, 0), false, "comment_line", 12, "Insert '//' at the beginning of the line after leading whitespace.", 66, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 125 },
{ PROC_LINKS(comment_line_toggle, 0), false, "comment_line_toggle", 19, "Turns uncommented lines into commented lines and vice versa for comments starting with '//'.", 92, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 149 },
{ PROC_LINKS(copy, 0), false, "copy", 4, "Copy the text in the range from the cursor to the mark onto the clipboard.", 74, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 117 },
{ PROC_LINKS(cursor_mark_swap, 0), false, "cursor_mark_swap", 16, "Swaps the position of the cursor and the mark.", 46, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 119 },
{ PROC_LINKS(custom_api_documentation, 0), true, "custom_api_documentation", 24, "Prompts the user to select a Custom API item then loads a doc buffer for that item", 82, "/opt/4coder/layer/custom/4coder_docs.cpp", 40, 172 },
{ PROC_LINKS(cut, 0), false, "cut", 3, "Cut the text in the range from the cursor to the mark onto the clipboard.", 73, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 126 },
{ PROC_LINKS(decrease_face_size, 0), false, "decrease_face_size", 18, "Decrease the size of the face used by the current buffer.", 57, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 762 },
{ PROC_LINKS(default_file_externally_modified, 0), false, "default_file_externally_modified", 32, "Notes the external modification of attached files by printing a message.", 72, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 2072 },
{ PROC_LINKS(default_startup, 0), false, "default_startup", 15, "Default command for responding to a startup event", 49, "/opt/4coder/layer/custom/4coder_default_hooks.cpp", 49, 10 },
{ PROC_LINKS(default_try_exit, 0), false, "default_try_exit", 16, "Default command for responding to a try-exit event", 50, "/opt/4coder/layer/custom/4coder_default_hooks.cpp", 49, 39 },
{ PROC_LINKS(default_view_input_handler, 0), false, "default_view_input_handler", 26, "Input consumption loop for default view behavior", 48, "/opt/4coder/layer/custom/4coder_default_hooks.cpp", 49, 83 },
{ PROC_LINKS(delete_alpha_numeric_boundary, 0), false, "delete_alpha_numeric_boundary", 29, "Delete characters between the cursor position and the first alphanumeric boundary to the right.", 95, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 159 },
{ PROC_LINKS(delete_char, 0), false, "delete_char", 11, "Deletes the character to the right of the cursor.", 49, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 74 },
{ PROC_LINKS(delete_current_scope, 0), false, "delete_current_scope", 20, "Deletes the braces surrounding the currently selected scope.  Leaves the contents within the scope.", 99, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 112 },
{ PROC_LINKS(delete_file_query, 0), false, "delete_file_query", 17, "Deletes the file of the current buffer if 4coder has the appropriate access rights. Will ask the user for confirmation first.", 125, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1388 },
{ PROC_LINKS(delete_line, 0), false, "delete_line", 11, "Delete the line the on which the cursor sits.", 45, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1560 },
{ PROC_LINKS(delete_range, 0), false, "delete_range", 12, "Deletes the text in the range between the cursor and the mark.", 62, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 129 },
{ PROC_LINKS(display_key_codes, 0), false, "display_key_codes", 17, "Example of input handling loop", 30, "/opt/4coder/layer/custom/4coder_examples.cpp", 44, 90 },
{ PROC_LINKS(display_text_input, 0), false, "display_text_input", 18, "Example of to_writable and leave_current_input_unhandled", 56, "/opt/4coder/layer/custom/4coder_examples.cpp", 44, 137 },
{ PROC_LINKS(double_backspace, 0), false, "double_backspace", 16, "Example of history group helpers", 32, "/opt/4coder/layer/custom/4coder_examples.cpp", 44, 10 },
{ PROC_LINKS(duplicate_line, 0), false, "duplicate_line", 14, "Create a copy of the line on which the cursor sits.", 51, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1546 },
{ PROC_LINKS(e, 0), false, "e", 1, "Vim: Open file", 14, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 888 },
{ PROC_LINKS(execute_any_cli, 0), false, "execute_any_cli", 15, "Run a shell command in the current directory and send its output to *compilation*.", 82, "/opt/4coder/layer/custom/4coder_cli_command.cpp", 47, 60 },
{ PROC_LINKS(execute_cli_with_output_buffer, 0), false, "execute_cli_with_output_buffer", 30, "Choose an output buffer, then run a shell command in the current directory.", 75, "/opt/4coder/layer/custom/4coder_cli_command.cpp", 47, 65 },
{ PROC_LINKS(execute_previous_cli, 0), false, "execute_previous_cli", 20, "Repeat the last shell command in its original directory and output buffer.", 74, "/opt/4coder/layer/custom/4coder_cli_command.cpp", 47, 20 },
{ PROC_LINKS(exit_4coder, 0), false, "exit_4coder", 11, "Attempts to close 4coder.", 25, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 851 },
{ PROC_LINKS(explorer, 0), false, "explorer", 8, "Opens file explorer in hot directory", 36, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 272 },
{ PROC_LINKS(f4_switch_syntax_option, 0), false, "f4_switch_syntax_option", 23, "Switches the syntax highlighting mode.", 38, "/opt/4coder/layer/vim/4coder_vim_draw.cpp", 41, 61 },
{ PROC_LINKS(find_divider_down, 0), false, "find_divider_down", 17, "Find //- divider below cursor", 29, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 266 },
{ PROC_LINKS(find_divider_up, 0), false, "find_divider_up", 15, "Find //- divider above cursor", 29, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 260 },
{ PROC_LINKS(fold_clear, 0), false, "fold_clear", 10, "Clears all folds in buffer", 26, "/opt/4coder/layer/vim/4coder_folds.hpp", 38, 131 },
{ PROC_LINKS(fold_pop_cursor, 0), false, "fold_pop_cursor", 15, "Pops fold at cursor", 19, "/opt/4coder/layer/vim/4coder_folds.hpp", 38, 144 },
{ PROC_LINKS(fold_range, 0), false, "fold_range", 10, "Folds cursor mark range", 23, "/opt/4coder/layer/vim/4coder_folds.hpp", 38, 160 },
{ PROC_LINKS(fold_toggle_cursor, 0), false, "fold_toggle_cursor", 18, "Toggles fold at cursor", 22, "/opt/4coder/layer/vim/4coder_folds.hpp", 38, 152 },
{ PROC_LINKS(format_all_buffers, 0), false, "format_all_buffers", 18, "Auto-indent and clean all loaded buffers", 40, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 111 },
{ PROC_LINKS(go_to_user_directory, 0), false, "go_to_user_directory", 20, "Go to the 4coder user directory", 31, "/opt/4coder/layer/custom/4coder_config.cpp", 42, 1657 },
{ PROC_LINKS(goto_beginning_of_file, 0), false, "goto_beginning_of_file", 22, "Sets the cursor to the beginning of the file.", 45, "/opt/4coder/layer/custom/4coder_helper.cpp", 42, 2254 },
{ PROC_LINKS(goto_end_of_file, 0), false, "goto_end_of_file", 16, "Sets the cursor to the end of the file.", 39, "/opt/4coder/layer/custom/4coder_helper.cpp", 42, 2262 },
{ PROC_LINKS(goto_first_jump, 0), false, "goto_first_jump", 15, "If a buffer containing jump locations has been locked in, goes to the first jump in the buffer.", 95, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 557 },
{ PROC_LINKS(goto_first_jump_same_panel_sticky, 0), false, "goto_first_jump_same_panel_sticky", 33, "If a buffer containing jump locations has been locked in, goes to the first jump in the buffer and views the buffer in the panel where the jump list was.", 153, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 574 },
{ PROC_LINKS(goto_jump_at_cursor, 0), false, "goto_jump_at_cursor", 19, "If the cursor is found to be on a jump location, parses the jump location and brings up the file and position in another view and changes the active panel to the view containing the jump.", 187, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 378 },
{ PROC_LINKS(goto_jump_at_cursor_same_panel, 0), false, "goto_jump_at_cursor_same_panel", 30, "If the cursor is found to be on a jump location, parses the jump location and brings up the file and position in this view, losing the compilation output or jump list.", 167, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 405 },
{ PROC_LINKS(goto_line, 0), false, "goto_line", 9, "Queries the user for a number, and jumps the cursor to the corresponding line.", 78, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 859 },
{ PROC_LINKS(goto_next_jump, 0), false, "goto_next_jump", 14, "If a buffer containing jump locations has been locked in, goes to the next jump in the buffer, skipping sub jump locations.", 123, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 495 },
{ PROC_LINKS(goto_next_jump_no_skips, 0), false, "goto_next_jump_no_skips", 23, "If a buffer containing jump locations has been locked in, goes to the next jump in the buffer, and does not skip sub jump locations.", 132, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 526 },
{ PROC_LINKS(goto_prev_jump, 0), false, "goto_prev_jump", 14, "If a buffer containing jump locations has been locked in, goes to the previous jump in the buffer, skipping sub jump locations.", 127, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 513 },
{ PROC_LINKS(goto_prev_jump_no_skips, 0), false, "goto_prev_jump_no_skips", 23, "If a buffer containing jump locations has been locked in, goes to the previous jump in the buffer, and does not skip sub jump locations.", 136, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 543 },
{ PROC_LINKS(hide_filebar, 0), false, "hide_filebar", 12, "Sets the current view to hide it's filebar.", 43, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 709 },
{ PROC_LINKS(hide_scrollbar, 0), false, "hide_scrollbar", 14, "Sets the current view to hide it's scrollbar.", 45, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 695 },
{ PROC_LINKS(hms_demo_tutorial, 0), false, "hms_demo_tutorial", 17, "Tutorial for built in 4coder bindings and features.", 51, "/opt/4coder/layer/custom/4coder_tutorial.cpp", 44, 869 },
{ PROC_LINKS(if0_off, 0), false, "if0_off", 7, "Surround the range between the cursor and mark with an '#if 0' and an '#endif'", 78, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 70 },
{ PROC_LINKS(if_read_only_goto_position, 0), false, "if_read_only_goto_position", 26, "If the buffer in the active view is writable, inserts a character, otherwise performs goto_jump_at_cursor.", 106, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 596 },
{ PROC_LINKS(if_read_only_goto_position_same_panel, 0), false, "if_read_only_goto_position_same_panel", 37, "If the buffer in the active view is writable, inserts a character, otherwise performs goto_jump_at_cursor_same_panel.", 117, "/opt/4coder/layer/custom/4coder_jump_sticky.cpp", 47, 613 },
{ PROC_LINKS(increase_face_size, 0), false, "increase_face_size", 18, "Increase the size of the face used by the current buffer.", 57, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 751 },
{ PROC_LINKS(interactive_kill_buffer, 0), true, "interactive_kill_buffer", 23, "Interactively kill an open buffer.", 34, "/opt/4coder/layer/custom/4coder_lists.cpp", 41, 513 },
{ PROC_LINKS(interactive_new, 0), true, "interactive_new", 15, "Interactively creates a new file.", 33, "/opt/4coder/layer/custom/4coder_lists.cpp", 41, 652 },
{ PROC_LINKS(interactive_open, 0), true, "interactive_open", 16, "Interactively opens a file.", 27, "/opt/4coder/layer/custom/4coder_lists.cpp", 41, 705 },
{ PROC_LINKS(interactive_open_or_new, 0), true, "interactive_open_or_new", 23, "Interactively open a file out of the file system.", 49, "/opt/4coder/layer/custom/4coder_lists.cpp", 41, 604 },
{ PROC_LINKS(interactive_switch_buffer, 0), true, "interactive_switch_buffer", 25, "Interactively switch to an open buffer.", 39, "/opt/4coder/layer/custom/4coder_lists.cpp", 41, 503 },
{ PROC_LINKS(jump_to_definition, 0), true, "jump_to_definition", 18, "List all definitions in the code index and jump to one chosen by the user.", 74, "/opt/4coder/layer/custom/4coder_code_index_listers.cpp", 54, 12 },
{ PROC_LINKS(jump_to_definition_at_cursor, 0), true, "jump_to_definition_at_cursor", 28, "Jump to the first definition in the code index matching an identifier at the cursor", 83, "/opt/4coder/layer/custom/4coder_code_index_listers.cpp", 54, 59 },
{ PROC_LINKS(jump_to_last_point, 0), false, "jump_to_last_point", 18, "Read from the top of the point stack and jump there; if already there pop the top and go to the next option", 107, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1341 },
{ PROC_LINKS(jumps, 0), false, "jumps", 5, "Vim: Interactive jump stack lister", 34, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 903 },
{ PROC_LINKS(keyboard_macro_finish_recording, 0), false, "keyboard_macro_finish_recording", 31, "Stop macro recording, do nothing if macro recording is not already started", 74, "/opt/4coder/layer/custom/4coder_keyboard_macro.cpp", 50, 54 },
{ PROC_LINKS(keyboard_macro_replay, 0), false, "keyboard_macro_replay", 21, "Replay the most recently recorded keyboard macro", 48, "/opt/4coder/layer/custom/4coder_keyboard_macro.cpp", 50, 77 },
{ PROC_LINKS(keyboard_macro_start_recording, 0), false, "keyboard_macro_start_recording", 30, "Start macro recording, do nothing if macro recording is already started", 71, "/opt/4coder/layer/custom/4coder_keyboard_macro.cpp", 50, 41 },
{ PROC_LINKS(kill_buffer, 0), false, "kill_buffer", 11, "Kills the current buffer.", 25, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1731 },
{ PROC_LINKS(kill_tutorial, 0), false, "kill_tutorial", 13, "If there is an active tutorial, kill it.", 40, "/opt/4coder/layer/custom/4coder_tutorial.cpp", 44, 9 },
{ PROC_LINKS(left_adjust_view, 0), false, "left_adjust_view", 16, "Sets the left size of the view near the x position of the cursor.", 65, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 209 },
{ PROC_LINKS(list_all_functions_all_buffers, 0), false, "list_all_functions_all_buffers", 30, "Creates a jump list of lines from all buffers that appear to define or declare functions.", 89, "/opt/4coder/layer/custom/4coder_function_list.cpp", 49, 304 },
{ PROC_LINKS(list_all_functions_all_buffers_lister, 0), true, "list_all_functions_all_buffers_lister", 37, "Creates a lister of locations that look like function definitions and declarations all buffers.", 95, "/opt/4coder/layer/custom/4coder_function_list.cpp", 49, 310 },
{ PROC_LINKS(list_all_functions_current_buffer, 0), false, "list_all_functions_current_buffer", 33, "Creates a jump list of lines of the current buffer that appear to define or declare functions.", 94, "/opt/4coder/layer/custom/4coder_function_list.cpp", 49, 278 },
{ PROC_LINKS(list_all_functions_current_buffer_lister, 0), true, "list_all_functions_current_buffer_lister", 40, "Creates a lister of locations that look like function definitions and declarations in the buffer.", 97, "/opt/4coder/layer/custom/4coder_function_list.cpp", 49, 288 },
{ PROC_LINKS(list_all_locations, 0), false, "list_all_locations", 18, "Queries the user for a string and lists all exact case-sensitive matches found in all open buffers.", 99, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 167 },
{ PROC_LINKS(list_all_locations_case_insensitive, 0), false, "list_all_locations_case_insensitive", 35, "Queries the user for a string and lists all exact case-insensitive matches found in all open buffers.", 101, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 179 },
{ PROC_LINKS(list_all_locations_of_identifier, 0), false, "list_all_locations_of_identifier", 32, "Reads a token or word under the cursor and lists all exact case-sensitive mathces in all open buffers.", 102, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 191 },
{ PROC_LINKS(list_all_locations_of_identifier_case_insensitive, 0), false, "list_all_locations_of_identifier_case_insensitive", 49, "Reads a token or word under the cursor and lists all exact case-insensitive mathces in all open buffers.", 104, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 197 },
{ PROC_LINKS(list_all_locations_of_selection, 0), false, "list_all_locations_of_selection", 31, "Lists locations of selection range", 34, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 291 },
{ PROC_LINKS(list_all_locations_of_selection_case_insensitive, 0), false, "list_all_locations_of_selection_case_insensitive", 48, "Reads the string in the selected range and lists all exact case-insensitive mathces in all open buffers.", 104, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 206 },
{ PROC_LINKS(list_all_locations_of_type_definition, 0), false, "list_all_locations_of_type_definition", 37, "Queries user for string, lists all locations of strings that appear to define a type whose name matches the input string.", 121, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 212 },
{ PROC_LINKS(list_all_locations_of_type_definition_of_identifier, 0), false, "list_all_locations_of_type_definition_of_identifier", 51, "Reads a token or word under the cursor and lists all locations of strings that appear to define a type whose name matches it.", 125, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 220 },
{ PROC_LINKS(list_all_substring_locations, 0), false, "list_all_substring_locations", 28, "Queries the user for a string and lists all case-sensitive substring matches found in all open buffers.", 103, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 173 },
{ PROC_LINKS(list_all_substring_locations_case_insensitive, 0), false, "list_all_substring_locations_case_insensitive", 45, "Queries the user for a string and lists all case-insensitive substring matches found in all open buffers.", 105, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 185 },
{ PROC_LINKS(load_project, 0), false, "load_project", 12, "Looks for a project.4coder file in the current directory and tries to load it.  Looks in parent directories until a project file is found or there are no more parents.", 167, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 905 },
{ PROC_LINKS(load_theme_current_buffer, 0), false, "load_theme_current_buffer", 25, "Parse the current buffer as a theme file and add the theme to the theme list. If the buffer has a .4coder postfix in it's name, it is removed when the name is saved.", 165, "/opt/4coder/layer/custom/4coder_config.cpp", 42, 1617 },
{ PROC_LINKS(load_themes_default_folder, 0), false, "load_themes_default_folder", 26, "Loads all the theme files in the default theme folder.", 54, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 552 },
{ PROC_LINKS(load_themes_hot_directory, 0), false, "load_themes_hot_directory", 25, "Loads all the theme files in the current hot directory.", 55, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 561 },
{ PROC_LINKS(make_directory_query, 0), false, "make_directory_query", 20, "Queries the user for a name and creates a new directory with the given name.", 76, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1500 },
{ PROC_LINKS(miblo_decrement_basic, 0), false, "miblo_decrement_basic", 21, "Decrement an integer under the cursor by one.", 45, "/opt/4coder/layer/custom/4coder_miblo_numbers.cpp", 49, 44 },
{ PROC_LINKS(miblo_decrement_time_stamp, 0), false, "miblo_decrement_time_stamp", 26, "Decrement a time stamp under the cursor by one second. (format [m]m:ss or h:mm:ss", 81, "/opt/4coder/layer/custom/4coder_miblo_numbers.cpp", 49, 237 },
{ PROC_LINKS(miblo_decrement_time_stamp_minute, 0), false, "miblo_decrement_time_stamp_minute", 33, "Decrement a time stamp under the cursor by one minute. (format [m]m:ss or h:mm:ss", 81, "/opt/4coder/layer/custom/4coder_miblo_numbers.cpp", 49, 249 },
{ PROC_LINKS(miblo_increment_basic, 0), false, "miblo_increment_basic", 21, "Increment an integer under the cursor by one.", 45, "/opt/4coder/layer/custom/4coder_miblo_numbers.cpp", 49, 29 },
{ PROC_LINKS(miblo_increment_time_stamp, 0), false, "miblo_increment_time_stamp", 26, "Increment a time stamp under the cursor by one second. (format [m]m:ss or h:mm:ss", 81, "/opt/4coder/layer/custom/4coder_miblo_numbers.cpp", 49, 231 },
{ PROC_LINKS(miblo_increment_time_stamp_minute, 0), false, "miblo_increment_time_stamp_minute", 33, "Increment a time stamp under the cursor by one minute. (format [m]m:ss or h:mm:ss", 81, "/opt/4coder/layer/custom/4coder_miblo_numbers.cpp", 49, 243 },
{ PROC_LINKS(mouse_wheel_change_face_size, 0), false, "mouse_wheel_change_face_size", 28, "Reads the state of the mouse wheel and uses it to either increase or decrease the face size.", 92, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 804 },
{ PROC_LINKS(mouse_wheel_scroll, 0), false, "mouse_wheel_scroll", 18, "Reads the scroll wheel value from the mouse state and scrolls accordingly.", 74, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 265 },
{ PROC_LINKS(move_down, 0), false, "move_down", 9, "Moves the cursor down one line.", 31, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 339 },
{ PROC_LINKS(move_down_10, 0), false, "move_down_10", 12, "Moves the cursor down ten lines.", 32, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 351 },
{ PROC_LINKS(move_down_textual, 0), false, "move_down_textual", 17, "Moves down to the next line of actual text, regardless of line wrapping.", 72, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 357 },
{ PROC_LINKS(move_down_to_blank_line, 0), false, "move_down_to_blank_line", 23, "Seeks the cursor down to the next blank line.", 45, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 410 },
{ PROC_LINKS(move_down_to_blank_line_end, 0), false, "move_down_to_blank_line_end", 27, "Seeks the cursor down to the next blank line and places it at the end of the line.", 82, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 434 },
{ PROC_LINKS(move_down_to_blank_line_skip_whitespace, 0), false, "move_down_to_blank_line_skip_whitespace", 39, "Seeks the cursor down to the next blank line and places it at the end of the line.", 82, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 422 },
{ PROC_LINKS(move_left, 0), false, "move_left", 9, "Moves the cursor one character to the left.", 43, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 440 },
{ PROC_LINKS(move_left_alpha_numeric_boundary, 0), false, "move_left_alpha_numeric_boundary", 32, "Seek left for boundary between alphanumeric characters and non-alphanumeric characters.", 87, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 517 },
{ PROC_LINKS(move_left_alpha_numeric_or_camel_boundary, 0), false, "move_left_alpha_numeric_or_camel_boundary", 41, "Seek left for boundary between alphanumeric characters or camel case word and non-alphanumeric characters.", 106, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 531 },
{ PROC_LINKS(move_left_token_boundary, 0), false, "move_left_token_boundary", 24, "Seek left for the next beginning of a token.", 44, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 489 },
{ PROC_LINKS(move_left_whitespace_boundary, 0), false, "move_left_whitespace_boundary", 29, "Seek left for the next boundary between whitespace and non-whitespace.", 70, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 474 },
{ PROC_LINKS(move_left_whitespace_or_token_boundary, 0), false, "move_left_whitespace_or_token_boundary", 38, "Seek left for the next end of a token or boundary between whitespace and non-whitespace.", 88, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 503 },
{ PROC_LINKS(move_line_down, 0), false, "move_line_down", 14, "Swaps the line under the cursor with the line below it, and moves the cursor down with it.", 90, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1540 },
{ PROC_LINKS(move_line_up, 0), false, "move_line_up", 12, "Swaps the line under the cursor with the line above it, and moves the cursor up with it.", 88, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1534 },
{ PROC_LINKS(move_right, 0), false, "move_right", 10, "Moves the cursor one character to the right.", 44, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 448 },
{ PROC_LINKS(move_right_alpha_numeric_boundary, 0), false, "move_right_alpha_numeric_boundary", 33, "Seek right for boundary between alphanumeric characters and non-alphanumeric characters.", 88, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 510 },
{ PROC_LINKS(move_right_alpha_numeric_or_camel_boundary, 0), false, "move_right_alpha_numeric_or_camel_boundary", 42, "Seek right for boundary between alphanumeric characters or camel case word and non-alphanumeric characters.", 107, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 524 },
{ PROC_LINKS(move_right_token_boundary, 0), false, "move_right_token_boundary", 25, "Seek right for the next end of a token.", 39, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 482 },
{ PROC_LINKS(move_right_whitespace_boundary, 0), false, "move_right_whitespace_boundary", 30, "Seek right for the next boundary between whitespace and non-whitespace.", 71, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 466 },
{ PROC_LINKS(move_right_whitespace_or_token_boundary, 0), false, "move_right_whitespace_or_token_boundary", 39, "Seek right for the next end of a token or boundary between whitespace and non-whitespace.", 89, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 496 },
{ PROC_LINKS(move_up, 0), false, "move_up", 7, "Moves the cursor up one line.", 29, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 333 },
{ PROC_LINKS(move_up_10, 0), false, "move_up_10", 10, "Moves the cursor up ten lines.", 30, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 345 },
{ PROC_LINKS(move_up_to_blank_line, 0), false, "move_up_to_blank_line", 21, "Seeks the cursor up to the next blank line.", 43, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 404 },
{ PROC_LINKS(move_up_to_blank_line_end, 0), false, "move_up_to_blank_line_end", 25, "Seeks the cursor up to the next blank line and places it at the end of the line.", 80, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 428 },
{ PROC_LINKS(move_up_to_blank_line_skip_whitespace, 0), false, "move_up_to_blank_line_skip_whitespace", 37, "Seeks the cursor up to the next blank line and places it at the end of the line.", 80, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 416 },
{ PROC_LINKS(multi_paste, 0), false, "multi_paste", 11, "Paste multiple entries from the clipboard at once", 49, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 259 },
{ PROC_LINKS(multi_paste_interactive, 0), false, "multi_paste_interactive", 23, "Paste multiple lines from the clipboard history, controlled with arrow keys", 75, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 401 },
{ PROC_LINKS(multi_paste_interactive_quick, 0), false, "multi_paste_interactive_quick", 29, "Paste multiple lines from the clipboard history, controlled by inputing the number of lines to paste", 100, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 410 },
{ PROC_LINKS(nasr_build_project_or_search, 0), false, "nasr_build_project_or_search", 28, "Runs the project's F1 command, or searches for a build script", 61, "/opt/4coder/layer/4coder_byp_build.cpp", 38, 203 },
{ PROC_LINKS(nasr_close_other_panels, 0), false, "nasr_close_other_panels", 23, "Close every panel except the active one.", 40, "/opt/4coder/layer/vim/4coder_vim_window.cpp", 43, 479 },
{ PROC_LINKS(nasr_complete, 0), false, "nasr_complete", 13, "Completes struct members after `.` or `->` when the type resolves, otherwise falls back to word_complete. Repeat to cycle.", 122, "/opt/4coder/layer/4coder_nasr_member_complete.cpp", 49, 446 },
{ PROC_LINKS(nasr_direnv_allow, 0), false, "nasr_direnv_allow", 17, "Runs `direnv allow` in the project directory to approve its .envrc, then reloads the environment.", 97, "/opt/4coder/layer/4coder_nasr_direnv.cpp", 40, 355 },
{ PROC_LINKS(nasr_direnv_reload, 0), false, "nasr_direnv_reload", 18, "Re-runs `direnv export json` in the project directory and applies it to 4coder's environment (e.g. after editing flake.nix or .envrc).", 134, "/opt/4coder/layer/4coder_nasr_direnv.cpp", 40, 346 },
{ PROC_LINKS(nasr_goto, 0), false, "nasr_goto", 9, "Opens the file in quotes at the cursor, else jumps to the definition under the cursor, else switches between the matching .h/.cpp file", 134, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 473 },
{ PROC_LINKS(nasr_jump_2char, 0), false, "nasr_jump_2char", 15, "Jump labels: type two characters, then the label. With a Vim operator, use the active panel and optionally preview the edit before applying it.", 143, "/opt/4coder/layer/4coder_nasr_jump.cpp", 38, 266 },
{ PROC_LINKS(nasr_jump_line, 0), false, "nasr_jump_line", 14, "Jump labels: label the first non-blank character of every visible line, then type a label to jump there.", 104, "/opt/4coder/layer/4coder_nasr_jump.cpp", 38, 273 },
{ PROC_LINKS(nasr_open_config, 0), false, "nasr_open_config", 16, "Opens config.4coder in the active panel", 39, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 48 },
{ PROC_LINKS(nasr_toggle_stock_filebar, 0), false, "nasr_toggle_stock_filebar", 25, "Toggles between the custom file bar and the stock 4coder file bar", 65, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 18 },
{ PROC_LINKS(newline_auto_close_brace, 0), false, "newline_auto_close_brace", 24, "Inserts a newline; right after typing `{` it also adds the closing `}` with an empty line between.", 98, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 177 },
{ PROC_LINKS(no_op, 0), false, "no_op", 5, "no op for binding keybinds to resolve without side effect", 57, "/opt/4coder/layer/vim/4coder_vim_helper.cpp", 43, 2 },
{ PROC_LINKS(open_all_code, 0), false, "open_all_code", 13, "Open all code in the current directory. File types are determined by extensions. An extension is considered code based on the extensions specified in 4coder.config.", 164, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 828 },
{ PROC_LINKS(open_all_code_recursive, 0), false, "open_all_code_recursive", 23, "Works as open_all_code but also runs in all subdirectories.", 59, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 837 },
{ PROC_LINKS(open_file_in_quotes, 0), false, "open_file_in_quotes", 19, "Reads a filename from surrounding '\"' characters and attempts to open the corresponding file.", 94, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1581 },
{ PROC_LINKS(open_in_other, 0), false, "open_in_other", 13, "Interactively opens a file in the other panel.", 46, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 2066 },
{ PROC_LINKS(open_long_braces, 0), false, "open_long_braces", 16, "At the cursor, insert a '{' and '}' separated by a blank line.", 62, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 46 },
{ PROC_LINKS(open_long_braces_break, 0), false, "open_long_braces_break", 22, "At the cursor, insert a '{' and '}break;' separated by a blank line.", 68, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 62 },
{ PROC_LINKS(open_long_braces_semicolon, 0), false, "open_long_braces_semicolon", 26, "At the cursor, insert a '{' and '};' separated by a blank line.", 63, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 54 },
{ PROC_LINKS(open_matching_file_cpp, 0), false, "open_matching_file_cpp", 22, "If the current file is a *.cpp or *.h, attempts to open the corresponding *.h or *.cpp file in the other view.", 110, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1664 },
{ PROC_LINKS(open_panel_hsplit, 0), false, "open_panel_hsplit", 17, "Create a new panel by horizontally splitting the active panel.", 62, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 382 },
{ PROC_LINKS(open_panel_vsplit, 0), false, "open_panel_vsplit", 17, "Create a new panel by vertically splitting the active panel.", 60, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 372 },
{ PROC_LINKS(open_peek_in_view, 0), false, "open_peek_in_view", 17, "Sets the active view to the current peeked buffer", 49, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 305 },
{ PROC_LINKS(page_down, 0), false, "page_down", 9, "Scrolls the view down one view height and moves the cursor down one view height.", 80, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 375 },
{ PROC_LINKS(page_up, 0), false, "page_up", 7, "Scrolls the view up one view height and moves the cursor up one view height.", 76, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 367 },
{ PROC_LINKS(paste, 0), false, "paste", 5, "At the cursor, insert the text at the top of the clipboard.", 59, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 156 },
{ PROC_LINKS(paste_and_indent, 0), false, "paste_and_indent", 16, "Paste from the top of clipboard and run auto-indent on the newly pasted text.", 77, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 233 },
{ PROC_LINKS(paste_next, 0), false, "paste_next", 10, "If the previous command was paste or paste_next, replaces the paste range with the next text down on the clipboard, otherwise operates as the paste command.", 156, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 190 },
{ PROC_LINKS(paste_next_and_indent, 0), false, "paste_next_and_indent", 21, "Paste the next item on the clipboard and run auto-indent on the newly pasted text.", 82, "/opt/4coder/layer/custom/4coder_clipboard.cpp", 45, 240 },
{ PROC_LINKS(place_in_scope, 0), false, "place_in_scope", 14, "Wraps the code contained in the range between cursor and mark with a new curly brace scope.", 91, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 106 },
{ PROC_LINKS(play_with_a_counter, 0), false, "play_with_a_counter", 19, "Example of query bar", 20, "/opt/4coder/layer/custom/4coder_examples.cpp", 44, 29 },
{ PROC_LINKS(profile_clear, 0), false, "profile_clear", 13, "Clear all profiling information from 4coder's self profiler.", 60, "/opt/4coder/layer/custom/4coder_profile.cpp", 43, 226 },
{ PROC_LINKS(profile_disable, 0), false, "profile_disable", 15, "Prevent 4coder's self profiler from gathering new profiling information.", 72, "/opt/4coder/layer/custom/4coder_profile.cpp", 43, 219 },
{ PROC_LINKS(profile_enable, 0), false, "profile_enable", 14, "Allow 4coder's self profiler to gather new profiling information.", 65, "/opt/4coder/layer/custom/4coder_profile.cpp", 43, 212 },
{ PROC_LINKS(profile_inspect, 0), true, "profile_inspect", 15, "Inspect all currently collected profiling information in 4coder's self profiler.", 80, "/opt/4coder/layer/custom/4coder_profile_inspect.cpp", 51, 879 },
{ PROC_LINKS(project_command_F1, 0), false, "project_command_F1", 18, "Run the command with index 1", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1061 },
{ PROC_LINKS(project_command_F10, 0), false, "project_command_F10", 19, "Run the command with index 10", 29, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1115 },
{ PROC_LINKS(project_command_F11, 0), false, "project_command_F11", 19, "Run the command with index 11", 29, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1121 },
{ PROC_LINKS(project_command_F12, 0), false, "project_command_F12", 19, "Run the command with index 12", 29, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1127 },
{ PROC_LINKS(project_command_F13, 0), false, "project_command_F13", 19, "Run the command with index 13", 29, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1133 },
{ PROC_LINKS(project_command_F14, 0), false, "project_command_F14", 19, "Run the command with index 14", 29, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1139 },
{ PROC_LINKS(project_command_F15, 0), false, "project_command_F15", 19, "Run the command with index 15", 29, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1145 },
{ PROC_LINKS(project_command_F16, 0), false, "project_command_F16", 19, "Run the command with index 16", 29, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1151 },
{ PROC_LINKS(project_command_F2, 0), false, "project_command_F2", 18, "Run the command with index 2", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1067 },
{ PROC_LINKS(project_command_F3, 0), false, "project_command_F3", 18, "Run the command with index 3", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1073 },
{ PROC_LINKS(project_command_F4, 0), false, "project_command_F4", 18, "Run the command with index 4", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1079 },
{ PROC_LINKS(project_command_F5, 0), false, "project_command_F5", 18, "Run the command with index 5", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1085 },
{ PROC_LINKS(project_command_F6, 0), false, "project_command_F6", 18, "Run the command with index 6", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1091 },
{ PROC_LINKS(project_command_F7, 0), false, "project_command_F7", 18, "Run the command with index 7", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1097 },
{ PROC_LINKS(project_command_F8, 0), false, "project_command_F8", 18, "Run the command with index 8", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1103 },
{ PROC_LINKS(project_command_F9, 0), false, "project_command_F9", 18, "Run the command with index 9", 28, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1109 },
{ PROC_LINKS(project_command_lister, 0), false, "project_command_lister", 22, "Open a lister of all commands in the currently loaded project.", 62, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1013 },
{ PROC_LINKS(project_fkey_command, 0), false, "project_fkey_command", 20, "Runs project commands but uses proper footer build panel", 56, "/opt/4coder/layer/4coder_byp_build.cpp", 38, 154 },
{ PROC_LINKS(project_go_to_root_directory, 0), false, "project_go_to_root_directory", 28, "Changes 4coder's hot directory to the root directory of the currently loaded project. With no loaded project nothing hapepns.", 125, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 977 },
{ PROC_LINKS(project_reprint, 0), false, "project_reprint", 15, "Prints the current project to the file it was loaded from; prints in the most recent project file version", 105, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1023 },
{ PROC_LINKS(q, 0), false, "q", 1, "Vim: Close panel, exits on closing last panel", 45, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 870 },
{ PROC_LINKS(q_force, 0), false, "q_force", 7, "Close this panel and discard its unshared changes. On the last panel, close the tab or quit without saving.", 107, "/opt/4coder/layer/4coder_byp_tabs.cpp", 37, 564 },
{ PROC_LINKS(qa, 0), false, "qa", 2, "Vim: Attempt to exit", 20, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 885 },
{ PROC_LINKS(qk, 0), false, "qk", 2, "Vim: Attempt to kill buffer and close panel", 43, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 882 },
{ PROC_LINKS(query_replace, 0), false, "query_replace", 13, "Queries the user for two strings, and incrementally replaces every occurence of the first string with the second string.", 120, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1287 },
{ PROC_LINKS(query_replace_identifier, 0), false, "query_replace_identifier", 24, "Queries the user for a string, and incrementally replace every occurence of the word or token found at the cursor with the specified string.", 140, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1308 },
{ PROC_LINKS(query_replace_selection, 0), false, "query_replace_selection", 23, "Queries the user for a string, and incrementally replace every occurence of the string found in the selected range with the specified string.", 141, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1324 },
{ PROC_LINKS(quick_swap_buffer, 0), false, "quick_swap_buffer", 17, "Change to the most recently used buffer in this view - or to the top of the buffer stack if the most recent doesn't exist anymore", 129, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1711 },
{ PROC_LINKS(redo, 0), false, "redo", 4, "Advances forwards through the undo history of the current buffer.", 65, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1893 },
{ PROC_LINKS(redo_all_buffers, 0), false, "redo_all_buffers", 16, "Advances forward through the undo history in the buffer containing the most recent regular edit.", 96, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1990 },
{ PROC_LINKS(reg, 0), false, "reg", 3, "Vim: Display registers", 22, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 64 },
{ PROC_LINKS(reload_config, 0), false, "reload_config", 13, "Reloads config.4coder file", 26, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 39 },
{ PROC_LINKS(rename_file_query, 0), false, "rename_file_query", 17, "Queries the user for a new name and renames the file of the current buffer, altering the buffer's name too.", 107, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1465 },
{ PROC_LINKS(reopen, 0), false, "reopen", 6, "Reopen the current buffer from the hard drive.", 46, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1749 },
{ PROC_LINKS(reopen_all_buffers, 0), false, "reopen_all_buffers", 18, "Reloads every open file from disk, keeping each view's scroll position.", 71, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 75 },
{ PROC_LINKS(replace_in_all_buffers, 0), false, "replace_in_all_buffers", 22, "Queries the user for a needle and string. Replaces all occurences of needle with string in all editable buffers.", 112, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1197 },
{ PROC_LINKS(replace_in_buffer, 0), false, "replace_in_buffer", 17, "Queries the user for a needle and string. Replaces all occurences of needle with string in the active buffer.", 109, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1188 },
{ PROC_LINKS(replace_in_range, 0), false, "replace_in_range", 16, "Queries the user for a needle and string. Replaces all occurences of needle with string in the range between cursor and the mark in the active buffer.", 150, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1179 },
{ PROC_LINKS(reset_face_size, 0), false, "reset_face_size", 15, "Resets face size to default", 27, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 136 },
{ PROC_LINKS(reverse_search, 0), false, "reverse_search", 14, "Begins an incremental search up through the current buffer for a user specified string.", 87, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1120 },
{ PROC_LINKS(reverse_search_identifier, 0), false, "reverse_search_identifier", 25, "Begins an incremental search up through the current buffer for the word or token under the cursor.", 98, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1132 },
{ PROC_LINKS(right_adjust_view, 0), false, "right_adjust_view", 17, "Sets the right size of the view near the x position of the cursor.", 66, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 45 },
{ PROC_LINKS(s, 0), false, "s", 1, "Vim: Substitute", 15, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 900 },
{ PROC_LINKS(save, 0), false, "save", 4, "Saves the current buffer.", 25, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1739 },
{ PROC_LINKS(save_all_dirty_buffers, 0), false, "save_all_dirty_buffers", 22, "Saves all buffers marked dirty (showing the '*' indicator).", 59, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 454 },
{ PROC_LINKS(save_to_query, 0), false, "save_to_query", 13, "Queries the user for a file name and saves the contents of the current buffer, altering the buffer's name too.", 110, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1432 },
{ PROC_LINKS(search, 0), false, "search", 6, "Begins an incremental search down through the current buffer for a user specified string.", 89, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1114 },
{ PROC_LINKS(search_identifier, 0), false, "search_identifier", 17, "Begins an incremental search down through the current buffer for the word or token under the cursor.", 100, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1126 },
{ PROC_LINKS(seek_beginning_of_line, 0), false, "seek_beginning_of_line", 22, "Seeks the cursor to the beginning of the visual line.", 53, "/opt/4coder/layer/custom/4coder_helper.cpp", 42, 2242 },
{ PROC_LINKS(seek_beginning_of_textual_line, 0), false, "seek_beginning_of_textual_line", 30, "Seeks the cursor to the beginning of the line across all text.", 62, "/opt/4coder/layer/custom/4coder_helper.cpp", 42, 2230 },
{ PROC_LINKS(seek_end_of_line, 0), false, "seek_end_of_line", 16, "Seeks the cursor to the end of the visual line.", 47, "/opt/4coder/layer/custom/4coder_helper.cpp", 42, 2248 },
{ PROC_LINKS(seek_end_of_textual_line, 0), false, "seek_end_of_textual_line", 24, "Seeks the cursor to the end of the line across all text.", 56, "/opt/4coder/layer/custom/4coder_helper.cpp", 42, 2236 },
{ PROC_LINKS(select_all, 0), false, "select_all", 10, "Puts the cursor at the top of the file, and the mark at the bottom of the file.", 79, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 540 },
{ PROC_LINKS(select_next_scope_absolute, 0), false, "select_next_scope_absolute", 26, "Finds the first scope started by '{' after the cursor and puts the cursor and mark on the '{' and '}'.", 102, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 57 },
{ PROC_LINKS(select_next_scope_after_current, 0), false, "select_next_scope_after_current", 31, "If a scope is selected, find first scope that starts after the selected scope. Otherwise find the first scope that starts after the cursor.", 139, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 66 },
{ PROC_LINKS(select_prev_scope_absolute, 0), false, "select_prev_scope_absolute", 26, "Finds the first scope started by '{' before the cursor and puts the cursor and mark on the '{' and '}'.", 103, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 82 },
{ PROC_LINKS(select_prev_top_most_scope, 0), false, "select_prev_top_most_scope", 26, "Finds the first scope that starts before the cursor, then finds the top most scope that contains that scope.", 108, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 99 },
{ PROC_LINKS(select_surrounding_scope, 0), false, "select_surrounding_scope", 24, "Finds the scope enclosed by '{' '}' surrounding the cursor and puts the cursor and mark on the '{' and '}'.", 107, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 27 },
{ PROC_LINKS(select_surrounding_scope_maximal, 0), false, "select_surrounding_scope_maximal", 32, "Selects the top-most scope that surrounds the cursor.", 53, "/opt/4coder/layer/custom/4coder_scope_commands.cpp", 50, 39 },
{ PROC_LINKS(set_eol_mode_from_contents, 0), false, "set_eol_mode_from_contents", 26, "Sets the buffer's line ending mode to match the contents of the buffer.", 71, "/opt/4coder/layer/custom/4coder_eol.cpp", 39, 125 },
{ PROC_LINKS(set_eol_mode_to_binary, 0), false, "set_eol_mode_to_binary", 22, "Puts the buffer in bin line ending mode.", 40, "/opt/4coder/layer/custom/4coder_eol.cpp", 39, 112 },
{ PROC_LINKS(set_eol_mode_to_crlf, 0), false, "set_eol_mode_to_crlf", 20, "Puts the buffer in crlf line ending mode.", 41, "/opt/4coder/layer/custom/4coder_eol.cpp", 39, 86 },
{ PROC_LINKS(set_eol_mode_to_lf, 0), false, "set_eol_mode_to_lf", 18, "Puts the buffer in lf line ending mode.", 39, "/opt/4coder/layer/custom/4coder_eol.cpp", 39, 99 },
{ PROC_LINKS(set_face_size, 0), false, "set_face_size", 13, "Set face size of the face used by the current buffer.", 53, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 731 },
{ PROC_LINKS(set_face_size_this_buffer, 0), false, "set_face_size_this_buffer", 25, "Set face size of the face used by the current buffer; if any other buffers are using the same face a new face is created so that only this buffer is effected", 157, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 773 },
{ PROC_LINKS(set_mark, 0), false, "set_mark", 8, "Sets the mark to the current position of the cursor.", 52, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 110 },
{ PROC_LINKS(set_mode_to_notepad_like, 0), false, "set_mode_to_notepad_like", 24, "Sets the edit mode to Notepad like.", 35, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 499 },
{ PROC_LINKS(set_mode_to_original, 0), false, "set_mode_to_original", 20, "Sets the edit mode to 4coder original.", 38, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 493 },
{ PROC_LINKS(setup_build_bat, 0), false, "setup_build_bat", 15, "Queries the user for several configuration options and initializes a new build batch script.", 92, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 995 },
{ PROC_LINKS(setup_build_bat_and_sh, 0), false, "setup_build_bat_and_sh", 22, "Queries the user for several configuration options and initializes a new build batch script.", 92, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1007 },
{ PROC_LINKS(setup_build_sh, 0), false, "setup_build_sh", 14, "Queries the user for several configuration options and initializes a new build shell script.", 92, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 1001 },
{ PROC_LINKS(setup_new_project, 0), false, "setup_new_project", 17, "Queries the user for several configuration options and initializes a new 4coder project with build scripts for every OS.", 120, "/opt/4coder/layer/custom/4coder_project_commands.cpp", 52, 988 },
{ PROC_LINKS(show_filebar, 0), false, "show_filebar", 12, "Sets the current view to show it's filebar.", 43, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 702 },
{ PROC_LINKS(show_scrollbar, 0), false, "show_scrollbar", 14, "Sets the current view to show it's scrollbar.", 45, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 688 },
{ PROC_LINKS(show_the_log_graph, 0), true, "show_the_log_graph", 18, "Parses *log* and displays the 'log graph' UI", 44, "/opt/4coder/layer/custom/4coder_log_parser.cpp", 46, 991 },
{ PROC_LINKS(snipe_backward_whitespace_or_token_boundary, 0), false, "snipe_backward_whitespace_or_token_boundary", 43, "Delete a single, whole token on or to the left of the cursor and post it to the clipboard.", 90, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 176 },
{ PROC_LINKS(snipe_forward_whitespace_or_token_boundary, 0), false, "snipe_forward_whitespace_or_token_boundary", 42, "Delete a single, whole token on or to the right of the cursor and post it to the clipboard.", 91, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 184 },
{ PROC_LINKS(snippet_lister, 0), true, "snippet_lister", 14, "Opens a snippet lister for inserting whole pre-written snippets of text.", 72, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 237 },
{ PROC_LINKS(sp, 0), false, "sp", 2, "Vim: Horizontal split", 21, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 897 },
{ PROC_LINKS(startup, 0), false, "startup", 7, "Responding to a startup event", 29, "/opt/4coder/layer/4coder_byp_hooks.cpp", 38, 28 },
{ PROC_LINKS(string_repeat, 0), false, "string_repeat", 13, "Example of query_user_string and query_user_number", 50, "/opt/4coder/layer/custom/4coder_examples.cpp", 44, 179 },
{ PROC_LINKS(suppress_mouse, 0), false, "suppress_mouse", 14, "Hides the mouse and causes all mosue input (clicks, position, wheel) to be ignored.", 83, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 475 },
{ PROC_LINKS(swap_panels, 0), false, "swap_panels", 11, "Swaps the active panel with it's sibling.", 41, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1689 },
{ PROC_LINKS(tab_close, 0), false, "tab_close", 9, "[TAB] closes current tab", 24, "/opt/4coder/layer/4coder_byp_tabs.cpp", 37, 558 },
{ PROC_LINKS(tab_new, 0), false, "tab_new", 7, "[TAB] create new tab with current buffer", 40, "/opt/4coder/layer/4coder_byp_tabs.cpp", 37, 545 },
{ PROC_LINKS(tab_next, 0), false, "tab_next", 8, "[TAB] switch to next tab in list", 32, "/opt/4coder/layer/4coder_byp_tabs.cpp", 37, 531 },
{ PROC_LINKS(tab_prev, 0), false, "tab_prev", 8, "[TAB] switch to prev tab in list", 32, "/opt/4coder/layer/4coder_byp_tabs.cpp", 37, 538 },
{ PROC_LINKS(tab_session_save, 0), false, "tab_session_save", 16, "[TAB] writes the tabs/layout to session_file now", 48, "/opt/4coder/layer/4coder_byp_tabs.cpp", 37, 596 },
{ PROC_LINKS(theme_lister, 0), true, "theme_lister", 12, "Opens an interactive list of all registered themes.", 51, "/opt/4coder/layer/4coder_byp_colors.cpp", 39, 98 },
{ PROC_LINKS(to_lowercase, 0), false, "to_lowercase", 12, "Converts all ascii text in the range between the cursor and the mark to lowercase.", 82, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 566 },
{ PROC_LINKS(to_uppercase, 0), false, "to_uppercase", 12, "Converts all ascii text in the range between the cursor and the mark to uppercase.", 82, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 553 },
{ PROC_LINKS(toggle_column_ruler, 0), false, "toggle_column_ruler", 19, "Toggles the column ruler. Set to cursor column when on.", 55, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 151 },
{ PROC_LINKS(toggle_filebar, 0), false, "toggle_filebar", 14, "Toggles the visibility status of the current view's filebar.", 60, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 716 },
{ PROC_LINKS(toggle_fps_meter, 0), false, "toggle_fps_meter", 16, "Toggles the visibility of the FPS performance meter", 51, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 725 },
{ PROC_LINKS(toggle_fullscreen, 0), false, "toggle_fullscreen", 17, "Toggle fullscreen mode on or off.  The change(s) do not take effect until the next frame.", 89, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 529 },
{ PROC_LINKS(toggle_highlight_enclosing_scopes, 0), false, "toggle_highlight_enclosing_scopes", 33, "In code files scopes surrounding the cursor are highlighted with distinguishing colors.", 87, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 513 },
{ PROC_LINKS(toggle_highlight_line_at_cursor, 0), false, "toggle_highlight_line_at_cursor", 31, "Toggles the line highlight at the cursor.", 41, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 505 },
{ PROC_LINKS(toggle_line_numbers, 0), false, "toggle_line_numbers", 19, "Toggles the left margin line numbers.", 37, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 830 },
{ PROC_LINKS(toggle_line_wrap, 0), false, "toggle_line_wrap", 16, "Toggles the line wrap setting on this buffer.", 45, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 838 },
{ PROC_LINKS(toggle_mouse, 0), false, "toggle_mouse", 12, "Toggles the mouse suppression mode, see suppress_mouse and allow_mouse.", 71, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 487 },
{ PROC_LINKS(toggle_paren_matching_helper, 0), false, "toggle_paren_matching_helper", 28, "In code files matching parentheses pairs are colored with distinguishing colors.", 80, "/opt/4coder/layer/custom/4coder_default_framework.cpp", 53, 521 },
{ PROC_LINKS(toggle_relative_numbers, 0), false, "toggle_relative_numbers", 23, "Toggles value for `relative_numbers`", 36, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 10 },
{ PROC_LINKS(toggle_scrollbars, 0), false, "toggle_scrollbars", 17, "Toggles value for `show_scrollbars`", 35, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 14 },
{ PROC_LINKS(toggle_show_hex_colors, 0), false, "toggle_show_hex_colors", 22, "Toggles value for `show_hex_colors`", 35, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 6 },
{ PROC_LINKS(toggle_show_whitespace, 0), false, "toggle_show_whitespace", 22, "Toggles the current buffer's whitespace visibility status.", 58, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 821 },
{ PROC_LINKS(toggle_virtual_whitespace, 0), false, "toggle_virtual_whitespace", 25, "Toggles virtual whitespace for all files.", 41, "/opt/4coder/layer/custom/4coder_code_index.cpp", 46, 1478 },
{ PROC_LINKS(trim_leading_ws, 0), false, "trim_leading_ws", 15, "Trims all leading ws", 20, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 103 },
{ PROC_LINKS(try_exit, 0), false, "try_exit", 8, "Saves the tab session, then runs the vim try-exit check", 55, "/opt/4coder/layer/4coder_byp_tabs.cpp", 37, 602 },
{ PROC_LINKS(tutorial_maximize, 0), false, "tutorial_maximize", 17, "Expand the tutorial window", 26, "/opt/4coder/layer/custom/4coder_tutorial.cpp", 44, 20 },
{ PROC_LINKS(tutorial_minimize, 0), false, "tutorial_minimize", 17, "Shrink the tutorial window", 26, "/opt/4coder/layer/custom/4coder_tutorial.cpp", 44, 34 },
{ PROC_LINKS(uncomment_line, 0), false, "uncomment_line", 14, "If present, delete '//' at the beginning of the line after leading whitespace.", 78, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 137 },
{ PROC_LINKS(undo, 0), false, "undo", 4, "Advances backwards through the undo history of the current buffer.", 66, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1841 },
{ PROC_LINKS(undo_all_buffers, 0), false, "undo_all_buffers", 16, "Advances backward through the undo history in the buffer containing the most recent regular edit.", 97, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1919 },
{ PROC_LINKS(view_buffer_other_panel, 0), false, "view_buffer_other_panel", 23, "Set the other non-active panel to view the buffer that the active panel views, and switch to that panel.", 104, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 1677 },
{ PROC_LINKS(view_jump_list_with_lister, 0), false, "view_jump_list_with_lister", 26, "When executed on a buffer with jumps, creates a persistent lister for all the jumps", 83, "/opt/4coder/layer/custom/4coder_jump_lister.cpp", 47, 63 },
{ PROC_LINKS(vim_command_mode, 0), true, "vim_command_mode", 16, "Enter Command Mode", 18, "/opt/4coder/layer/vim/4coder_vim_lists.cpp", 42, 19 },
{ PROC_LINKS(vim_dec_buffer_peek, 0), false, "vim_dec_buffer_peek", 19, "Decrements buffer peek index", 28, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 29 },
{ PROC_LINKS(vim_inc_buffer_peek, 0), false, "vim_inc_buffer_peek", 19, "Incremenets buffer peek index", 29, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 21 },
{ PROC_LINKS(vim_interactive_open_or_new, 0), true, "vim_interactive_open_or_new", 27, "Interactively open a file out of the file system.", 49, "/opt/4coder/layer/vim/4coder_vim_lists.cpp", 42, 156 },
{ PROC_LINKS(vim_jump_lister, 0), true, "vim_jump_lister", 15, "Opens an interactive lists of the views jumps", 45, "/opt/4coder/layer/vim/4coder_vim_lists.cpp", 42, 347 },
{ PROC_LINKS(vim_list_all_functions_current_buffer_lister, 0), true, "vim_list_all_functions_current_buffer_lister", 44, "Creates a lister of locations that look like function definitions and declarations in the buffer.", 97, "/opt/4coder/layer/vim/4coder_vim_lists.cpp", 42, 268 },
{ PROC_LINKS(vim_mouse_wheel_scroll, 0), false, "vim_mouse_wheel_scroll", 22, "Scroll the footer under the pointer or scroll the editor view.", 62, "/opt/4coder/layer/vim/4coder_vim_peek.cpp", 41, 90 },
{ PROC_LINKS(vim_proj_cmd_lister, 0), true, "vim_proj_cmd_lister", 19, "Opens an interactive list of all project commands.", 50, "/opt/4coder/layer/vim/4coder_vim_lists.cpp", 42, 284 },
{ PROC_LINKS(vim_scoll_buffer_peek_down, 0), false, "vim_scoll_buffer_peek_down", 26, "Scrolls buffer peek down", 24, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 41 },
{ PROC_LINKS(vim_scoll_buffer_peek_up, 0), false, "vim_scoll_buffer_peek_up", 24, "Scrolls buffer peek up", 22, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 37 },
{ PROC_LINKS(vim_switch_lister, 0), true, "vim_switch_lister", 17, "Opens an interactive list of all loaded buffers.", 48, "/opt/4coder/layer/vim/4coder_vim_lists.cpp", 42, 207 },
{ PROC_LINKS(vim_toggle_relative_line_num, 0), false, "vim_toggle_relative_line_num", 28, "Toggles relative line numbers", 29, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 3 },
{ PROC_LINKS(vim_toggle_show_buffer_peek, 0), false, "vim_toggle_show_buffer_peek", 27, "Toggles buffer peek", 19, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 7 },
{ PROC_LINKS(vim_view_input_handler, 0), false, "vim_view_input_handler", 22, "Input consumption loop for vim behavior", 39, "/opt/4coder/layer/vim/4coder_vim_hooks.cpp", 42, 2 },
{ PROC_LINKS(vs, 0), false, "vs", 2, "Vim: Vertical split", 19, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 894 },
{ PROC_LINKS(w, 0), false, "w", 1, "Vim: Saves the buffer", 21, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 861 },
{ PROC_LINKS(word_complete, 0), false, "word_complete", 13, "Iteratively tries completing the word to the left of the cursor with other words in open buffers that have the same prefix string.", 130, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 429 },
{ PROC_LINKS(word_complete_drop_down, 0), false, "word_complete_drop_down", 23, "Word complete with drop down menu.", 34, "/opt/4coder/layer/custom/4coder_search.cpp", 42, 675 },
{ PROC_LINKS(wq, 0), false, "wq", 2, "Vim: Saves and quits the buffer", 31, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 864 },
{ PROC_LINKS(wqa, 0), false, "wqa", 3, "Vim: Saves and quits all buffers", 32, "/opt/4coder/layer/vim/4coder_vim_commands.cpp", 45, 867 },
{ PROC_LINKS(write_block, 0), false, "write_block", 11, "At the cursor, insert a block comment.", 38, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 94 },
{ PROC_LINKS(write_hack, 0), false, "write_hack", 10, "At the cursor, insert a '// HACK' comment, includes user name if it was specified in config.4coder.", 99, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 82 },
{ PROC_LINKS(write_note, 0), false, "write_note", 10, "At the cursor, insert a '// NOTE' comment, includes user name if it was specified in config.4coder.", 99, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 88 },
{ PROC_LINKS(write_space, 0), false, "write_space", 11, "Inserts a space.", 16, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 62 },
{ PROC_LINKS(write_text_and_auto_indent, 0), false, "write_text_and_auto_indent", 26, "Inserts text and auto-indents the line on which the cursor sits if any of the text contains 'layout punctuation' such as ;:{}()[]# and new lines.", 145, "/opt/4coder/layer/custom/4coder_auto_indent.cpp", 47, 440 },
{ PROC_LINKS(write_text_input, 0), false, "write_text_input", 16, "Inserts whatever text was used to trigger this command.", 55, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 167 },
{ PROC_LINKS(write_todo, 0), false, "write_todo", 10, "At the cursor, insert a '// TODO' comment, includes user name if it was specified in config.4coder.", 99, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 76 },
{ PROC_LINKS(write_underscore, 0), false, "write_underscore", 16, "Inserts an underscore.", 22, "/opt/4coder/layer/custom/4coder_base_commands.cpp", 49, 68 },
{ PROC_LINKS(write_zero_struct, 0), false, "write_zero_struct", 17, "At the cursor, insert a ' = {};'.", 33, "/opt/4coder/layer/custom/4coder_combined_write_commands.cpp", 59, 100 },
{ PROC_LINKS(zbyp_reload_project, 0), false, "zbyp_reload_project", 19, "Reloads the project.4coder file", 31, "/opt/4coder/layer/4coder_byp_commands.cpp", 41, 61 },
};
static i32 fcoder_metacmd_ID_allow_mouse = 0;
static i32 fcoder_metacmd_ID_auto_indent_line_at_cursor = 1;
static i32 fcoder_metacmd_ID_auto_indent_range = 2;
static i32 fcoder_metacmd_ID_auto_indent_whole_file = 3;
static i32 fcoder_metacmd_ID_b = 4;
static i32 fcoder_metacmd_ID_backspace_alpha_numeric_boundary = 5;
static i32 fcoder_metacmd_ID_backspace_char = 6;
static i32 fcoder_metacmd_ID_basic_change_active_panel = 7;
static i32 fcoder_metacmd_ID_begin_clipboard_collection_mode = 8;
static i32 fcoder_metacmd_ID_build_in_build_panel = 9;
static i32 fcoder_metacmd_ID_build_project = 10;
static i32 fcoder_metacmd_ID_build_search = 11;
static i32 fcoder_metacmd_ID_center_view = 12;
static i32 fcoder_metacmd_ID_change_active_panel = 13;
static i32 fcoder_metacmd_ID_change_active_panel_backwards = 14;
static i32 fcoder_metacmd_ID_change_to_build_panel = 15;
static i32 fcoder_metacmd_ID_clean_all_lines = 16;
static i32 fcoder_metacmd_ID_clean_trailing_whitespace = 17;
static i32 fcoder_metacmd_ID_clear_all_themes = 18;
static i32 fcoder_metacmd_ID_clear_clipboard = 19;
static i32 fcoder_metacmd_ID_clear_jumps = 20;
static i32 fcoder_metacmd_ID_click_set_cursor = 21;
static i32 fcoder_metacmd_ID_click_set_cursor_and_mark = 22;
static i32 fcoder_metacmd_ID_click_set_cursor_if_lbutton = 23;
static i32 fcoder_metacmd_ID_click_set_mark = 24;
static i32 fcoder_metacmd_ID_clipboard_record_clip = 25;
static i32 fcoder_metacmd_ID_close_all_buffers = 26;
static i32 fcoder_metacmd_ID_close_all_code = 27;
static i32 fcoder_metacmd_ID_close_build_panel = 28;
static i32 fcoder_metacmd_ID_close_panel = 29;
static i32 fcoder_metacmd_ID_command_documentation = 30;
static i32 fcoder_metacmd_ID_command_lister = 31;
static i32 fcoder_metacmd_ID_comment_line = 32;
static i32 fcoder_metacmd_ID_comment_line_toggle = 33;
static i32 fcoder_metacmd_ID_copy = 34;
static i32 fcoder_metacmd_ID_cursor_mark_swap = 35;
static i32 fcoder_metacmd_ID_custom_api_documentation = 36;
static i32 fcoder_metacmd_ID_cut = 37;
static i32 fcoder_metacmd_ID_decrease_face_size = 38;
static i32 fcoder_metacmd_ID_default_file_externally_modified = 39;
static i32 fcoder_metacmd_ID_default_startup = 40;
static i32 fcoder_metacmd_ID_default_try_exit = 41;
static i32 fcoder_metacmd_ID_default_view_input_handler = 42;
static i32 fcoder_metacmd_ID_delete_alpha_numeric_boundary = 43;
static i32 fcoder_metacmd_ID_delete_char = 44;
static i32 fcoder_metacmd_ID_delete_current_scope = 45;
static i32 fcoder_metacmd_ID_delete_file_query = 46;
static i32 fcoder_metacmd_ID_delete_line = 47;
static i32 fcoder_metacmd_ID_delete_range = 48;
static i32 fcoder_metacmd_ID_display_key_codes = 49;
static i32 fcoder_metacmd_ID_display_text_input = 50;
static i32 fcoder_metacmd_ID_double_backspace = 51;
static i32 fcoder_metacmd_ID_duplicate_line = 52;
static i32 fcoder_metacmd_ID_e = 53;
static i32 fcoder_metacmd_ID_execute_any_cli = 54;
static i32 fcoder_metacmd_ID_execute_cli_with_output_buffer = 55;
static i32 fcoder_metacmd_ID_execute_previous_cli = 56;
static i32 fcoder_metacmd_ID_exit_4coder = 57;
static i32 fcoder_metacmd_ID_explorer = 58;
static i32 fcoder_metacmd_ID_f4_switch_syntax_option = 59;
static i32 fcoder_metacmd_ID_find_divider_down = 60;
static i32 fcoder_metacmd_ID_find_divider_up = 61;
static i32 fcoder_metacmd_ID_fold_clear = 62;
static i32 fcoder_metacmd_ID_fold_pop_cursor = 63;
static i32 fcoder_metacmd_ID_fold_range = 64;
static i32 fcoder_metacmd_ID_fold_toggle_cursor = 65;
static i32 fcoder_metacmd_ID_format_all_buffers = 66;
static i32 fcoder_metacmd_ID_go_to_user_directory = 67;
static i32 fcoder_metacmd_ID_goto_beginning_of_file = 68;
static i32 fcoder_metacmd_ID_goto_end_of_file = 69;
static i32 fcoder_metacmd_ID_goto_first_jump = 70;
static i32 fcoder_metacmd_ID_goto_first_jump_same_panel_sticky = 71;
static i32 fcoder_metacmd_ID_goto_jump_at_cursor = 72;
static i32 fcoder_metacmd_ID_goto_jump_at_cursor_same_panel = 73;
static i32 fcoder_metacmd_ID_goto_line = 74;
static i32 fcoder_metacmd_ID_goto_next_jump = 75;
static i32 fcoder_metacmd_ID_goto_next_jump_no_skips = 76;
static i32 fcoder_metacmd_ID_goto_prev_jump = 77;
static i32 fcoder_metacmd_ID_goto_prev_jump_no_skips = 78;
static i32 fcoder_metacmd_ID_hide_filebar = 79;
static i32 fcoder_metacmd_ID_hide_scrollbar = 80;
static i32 fcoder_metacmd_ID_hms_demo_tutorial = 81;
static i32 fcoder_metacmd_ID_if0_off = 82;
static i32 fcoder_metacmd_ID_if_read_only_goto_position = 83;
static i32 fcoder_metacmd_ID_if_read_only_goto_position_same_panel = 84;
static i32 fcoder_metacmd_ID_increase_face_size = 85;
static i32 fcoder_metacmd_ID_interactive_kill_buffer = 86;
static i32 fcoder_metacmd_ID_interactive_new = 87;
static i32 fcoder_metacmd_ID_interactive_open = 88;
static i32 fcoder_metacmd_ID_interactive_open_or_new = 89;
static i32 fcoder_metacmd_ID_interactive_switch_buffer = 90;
static i32 fcoder_metacmd_ID_jump_to_definition = 91;
static i32 fcoder_metacmd_ID_jump_to_definition_at_cursor = 92;
static i32 fcoder_metacmd_ID_jump_to_last_point = 93;
static i32 fcoder_metacmd_ID_jumps = 94;
static i32 fcoder_metacmd_ID_keyboard_macro_finish_recording = 95;
static i32 fcoder_metacmd_ID_keyboard_macro_replay = 96;
static i32 fcoder_metacmd_ID_keyboard_macro_start_recording = 97;
static i32 fcoder_metacmd_ID_kill_buffer = 98;
static i32 fcoder_metacmd_ID_kill_tutorial = 99;
static i32 fcoder_metacmd_ID_left_adjust_view = 100;
static i32 fcoder_metacmd_ID_list_all_functions_all_buffers = 101;
static i32 fcoder_metacmd_ID_list_all_functions_all_buffers_lister = 102;
static i32 fcoder_metacmd_ID_list_all_functions_current_buffer = 103;
static i32 fcoder_metacmd_ID_list_all_functions_current_buffer_lister = 104;
static i32 fcoder_metacmd_ID_list_all_locations = 105;
static i32 fcoder_metacmd_ID_list_all_locations_case_insensitive = 106;
static i32 fcoder_metacmd_ID_list_all_locations_of_identifier = 107;
static i32 fcoder_metacmd_ID_list_all_locations_of_identifier_case_insensitive = 108;
static i32 fcoder_metacmd_ID_list_all_locations_of_selection = 109;
static i32 fcoder_metacmd_ID_list_all_locations_of_selection_case_insensitive = 110;
static i32 fcoder_metacmd_ID_list_all_locations_of_type_definition = 111;
static i32 fcoder_metacmd_ID_list_all_locations_of_type_definition_of_identifier = 112;
static i32 fcoder_metacmd_ID_list_all_substring_locations = 113;
static i32 fcoder_metacmd_ID_list_all_substring_locations_case_insensitive = 114;
static i32 fcoder_metacmd_ID_load_project = 115;
static i32 fcoder_metacmd_ID_load_theme_current_buffer = 116;
static i32 fcoder_metacmd_ID_load_themes_default_folder = 117;
static i32 fcoder_metacmd_ID_load_themes_hot_directory = 118;
static i32 fcoder_metacmd_ID_make_directory_query = 119;
static i32 fcoder_metacmd_ID_miblo_decrement_basic = 120;
static i32 fcoder_metacmd_ID_miblo_decrement_time_stamp = 121;
static i32 fcoder_metacmd_ID_miblo_decrement_time_stamp_minute = 122;
static i32 fcoder_metacmd_ID_miblo_increment_basic = 123;
static i32 fcoder_metacmd_ID_miblo_increment_time_stamp = 124;
static i32 fcoder_metacmd_ID_miblo_increment_time_stamp_minute = 125;
static i32 fcoder_metacmd_ID_mouse_wheel_change_face_size = 126;
static i32 fcoder_metacmd_ID_mouse_wheel_scroll = 127;
static i32 fcoder_metacmd_ID_move_down = 128;
static i32 fcoder_metacmd_ID_move_down_10 = 129;
static i32 fcoder_metacmd_ID_move_down_textual = 130;
static i32 fcoder_metacmd_ID_move_down_to_blank_line = 131;
static i32 fcoder_metacmd_ID_move_down_to_blank_line_end = 132;
static i32 fcoder_metacmd_ID_move_down_to_blank_line_skip_whitespace = 133;
static i32 fcoder_metacmd_ID_move_left = 134;
static i32 fcoder_metacmd_ID_move_left_alpha_numeric_boundary = 135;
static i32 fcoder_metacmd_ID_move_left_alpha_numeric_or_camel_boundary = 136;
static i32 fcoder_metacmd_ID_move_left_token_boundary = 137;
static i32 fcoder_metacmd_ID_move_left_whitespace_boundary = 138;
static i32 fcoder_metacmd_ID_move_left_whitespace_or_token_boundary = 139;
static i32 fcoder_metacmd_ID_move_line_down = 140;
static i32 fcoder_metacmd_ID_move_line_up = 141;
static i32 fcoder_metacmd_ID_move_right = 142;
static i32 fcoder_metacmd_ID_move_right_alpha_numeric_boundary = 143;
static i32 fcoder_metacmd_ID_move_right_alpha_numeric_or_camel_boundary = 144;
static i32 fcoder_metacmd_ID_move_right_token_boundary = 145;
static i32 fcoder_metacmd_ID_move_right_whitespace_boundary = 146;
static i32 fcoder_metacmd_ID_move_right_whitespace_or_token_boundary = 147;
static i32 fcoder_metacmd_ID_move_up = 148;
static i32 fcoder_metacmd_ID_move_up_10 = 149;
static i32 fcoder_metacmd_ID_move_up_to_blank_line = 150;
static i32 fcoder_metacmd_ID_move_up_to_blank_line_end = 151;
static i32 fcoder_metacmd_ID_move_up_to_blank_line_skip_whitespace = 152;
static i32 fcoder_metacmd_ID_multi_paste = 153;
static i32 fcoder_metacmd_ID_multi_paste_interactive = 154;
static i32 fcoder_metacmd_ID_multi_paste_interactive_quick = 155;
static i32 fcoder_metacmd_ID_nasr_build_project_or_search = 156;
static i32 fcoder_metacmd_ID_nasr_close_other_panels = 157;
static i32 fcoder_metacmd_ID_nasr_complete = 158;
static i32 fcoder_metacmd_ID_nasr_direnv_allow = 159;
static i32 fcoder_metacmd_ID_nasr_direnv_reload = 160;
static i32 fcoder_metacmd_ID_nasr_goto = 161;
static i32 fcoder_metacmd_ID_nasr_jump_2char = 162;
static i32 fcoder_metacmd_ID_nasr_jump_line = 163;
static i32 fcoder_metacmd_ID_nasr_open_config = 164;
static i32 fcoder_metacmd_ID_nasr_toggle_stock_filebar = 165;
static i32 fcoder_metacmd_ID_newline_auto_close_brace = 166;
static i32 fcoder_metacmd_ID_no_op = 167;
static i32 fcoder_metacmd_ID_open_all_code = 168;
static i32 fcoder_metacmd_ID_open_all_code_recursive = 169;
static i32 fcoder_metacmd_ID_open_file_in_quotes = 170;
static i32 fcoder_metacmd_ID_open_in_other = 171;
static i32 fcoder_metacmd_ID_open_long_braces = 172;
static i32 fcoder_metacmd_ID_open_long_braces_break = 173;
static i32 fcoder_metacmd_ID_open_long_braces_semicolon = 174;
static i32 fcoder_metacmd_ID_open_matching_file_cpp = 175;
static i32 fcoder_metacmd_ID_open_panel_hsplit = 176;
static i32 fcoder_metacmd_ID_open_panel_vsplit = 177;
static i32 fcoder_metacmd_ID_open_peek_in_view = 178;
static i32 fcoder_metacmd_ID_page_down = 179;
static i32 fcoder_metacmd_ID_page_up = 180;
static i32 fcoder_metacmd_ID_paste = 181;
static i32 fcoder_metacmd_ID_paste_and_indent = 182;
static i32 fcoder_metacmd_ID_paste_next = 183;
static i32 fcoder_metacmd_ID_paste_next_and_indent = 184;
static i32 fcoder_metacmd_ID_place_in_scope = 185;
static i32 fcoder_metacmd_ID_play_with_a_counter = 186;
static i32 fcoder_metacmd_ID_profile_clear = 187;
static i32 fcoder_metacmd_ID_profile_disable = 188;
static i32 fcoder_metacmd_ID_profile_enable = 189;
static i32 fcoder_metacmd_ID_profile_inspect = 190;
static i32 fcoder_metacmd_ID_project_command_F1 = 191;
static i32 fcoder_metacmd_ID_project_command_F10 = 192;
static i32 fcoder_metacmd_ID_project_command_F11 = 193;
static i32 fcoder_metacmd_ID_project_command_F12 = 194;
static i32 fcoder_metacmd_ID_project_command_F13 = 195;
static i32 fcoder_metacmd_ID_project_command_F14 = 196;
static i32 fcoder_metacmd_ID_project_command_F15 = 197;
static i32 fcoder_metacmd_ID_project_command_F16 = 198;
static i32 fcoder_metacmd_ID_project_command_F2 = 199;
static i32 fcoder_metacmd_ID_project_command_F3 = 200;
static i32 fcoder_metacmd_ID_project_command_F4 = 201;
static i32 fcoder_metacmd_ID_project_command_F5 = 202;
static i32 fcoder_metacmd_ID_project_command_F6 = 203;
static i32 fcoder_metacmd_ID_project_command_F7 = 204;
static i32 fcoder_metacmd_ID_project_command_F8 = 205;
static i32 fcoder_metacmd_ID_project_command_F9 = 206;
static i32 fcoder_metacmd_ID_project_command_lister = 207;
static i32 fcoder_metacmd_ID_project_fkey_command = 208;
static i32 fcoder_metacmd_ID_project_go_to_root_directory = 209;
static i32 fcoder_metacmd_ID_project_reprint = 210;
static i32 fcoder_metacmd_ID_q = 211;
static i32 fcoder_metacmd_ID_q_force = 212;
static i32 fcoder_metacmd_ID_qa = 213;
static i32 fcoder_metacmd_ID_qk = 214;
static i32 fcoder_metacmd_ID_query_replace = 215;
static i32 fcoder_metacmd_ID_query_replace_identifier = 216;
static i32 fcoder_metacmd_ID_query_replace_selection = 217;
static i32 fcoder_metacmd_ID_quick_swap_buffer = 218;
static i32 fcoder_metacmd_ID_redo = 219;
static i32 fcoder_metacmd_ID_redo_all_buffers = 220;
static i32 fcoder_metacmd_ID_reg = 221;
static i32 fcoder_metacmd_ID_reload_config = 222;
static i32 fcoder_metacmd_ID_rename_file_query = 223;
static i32 fcoder_metacmd_ID_reopen = 224;
static i32 fcoder_metacmd_ID_reopen_all_buffers = 225;
static i32 fcoder_metacmd_ID_replace_in_all_buffers = 226;
static i32 fcoder_metacmd_ID_replace_in_buffer = 227;
static i32 fcoder_metacmd_ID_replace_in_range = 228;
static i32 fcoder_metacmd_ID_reset_face_size = 229;
static i32 fcoder_metacmd_ID_reverse_search = 230;
static i32 fcoder_metacmd_ID_reverse_search_identifier = 231;
static i32 fcoder_metacmd_ID_right_adjust_view = 232;
static i32 fcoder_metacmd_ID_s = 233;
static i32 fcoder_metacmd_ID_save = 234;
static i32 fcoder_metacmd_ID_save_all_dirty_buffers = 235;
static i32 fcoder_metacmd_ID_save_to_query = 236;
static i32 fcoder_metacmd_ID_search = 237;
static i32 fcoder_metacmd_ID_search_identifier = 238;
static i32 fcoder_metacmd_ID_seek_beginning_of_line = 239;
static i32 fcoder_metacmd_ID_seek_beginning_of_textual_line = 240;
static i32 fcoder_metacmd_ID_seek_end_of_line = 241;
static i32 fcoder_metacmd_ID_seek_end_of_textual_line = 242;
static i32 fcoder_metacmd_ID_select_all = 243;
static i32 fcoder_metacmd_ID_select_next_scope_absolute = 244;
static i32 fcoder_metacmd_ID_select_next_scope_after_current = 245;
static i32 fcoder_metacmd_ID_select_prev_scope_absolute = 246;
static i32 fcoder_metacmd_ID_select_prev_top_most_scope = 247;
static i32 fcoder_metacmd_ID_select_surrounding_scope = 248;
static i32 fcoder_metacmd_ID_select_surrounding_scope_maximal = 249;
static i32 fcoder_metacmd_ID_set_eol_mode_from_contents = 250;
static i32 fcoder_metacmd_ID_set_eol_mode_to_binary = 251;
static i32 fcoder_metacmd_ID_set_eol_mode_to_crlf = 252;
static i32 fcoder_metacmd_ID_set_eol_mode_to_lf = 253;
static i32 fcoder_metacmd_ID_set_face_size = 254;
static i32 fcoder_metacmd_ID_set_face_size_this_buffer = 255;
static i32 fcoder_metacmd_ID_set_mark = 256;
static i32 fcoder_metacmd_ID_set_mode_to_notepad_like = 257;
static i32 fcoder_metacmd_ID_set_mode_to_original = 258;
static i32 fcoder_metacmd_ID_setup_build_bat = 259;
static i32 fcoder_metacmd_ID_setup_build_bat_and_sh = 260;
static i32 fcoder_metacmd_ID_setup_build_sh = 261;
static i32 fcoder_metacmd_ID_setup_new_project = 262;
static i32 fcoder_metacmd_ID_show_filebar = 263;
static i32 fcoder_metacmd_ID_show_scrollbar = 264;
static i32 fcoder_metacmd_ID_show_the_log_graph = 265;
static i32 fcoder_metacmd_ID_snipe_backward_whitespace_or_token_boundary = 266;
static i32 fcoder_metacmd_ID_snipe_forward_whitespace_or_token_boundary = 267;
static i32 fcoder_metacmd_ID_snippet_lister = 268;
static i32 fcoder_metacmd_ID_sp = 269;
static i32 fcoder_metacmd_ID_startup = 270;
static i32 fcoder_metacmd_ID_string_repeat = 271;
static i32 fcoder_metacmd_ID_suppress_mouse = 272;
static i32 fcoder_metacmd_ID_swap_panels = 273;
static i32 fcoder_metacmd_ID_tab_close = 274;
static i32 fcoder_metacmd_ID_tab_new = 275;
static i32 fcoder_metacmd_ID_tab_next = 276;
static i32 fcoder_metacmd_ID_tab_prev = 277;
static i32 fcoder_metacmd_ID_tab_session_save = 278;
static i32 fcoder_metacmd_ID_theme_lister = 279;
static i32 fcoder_metacmd_ID_to_lowercase = 280;
static i32 fcoder_metacmd_ID_to_uppercase = 281;
static i32 fcoder_metacmd_ID_toggle_column_ruler = 282;
static i32 fcoder_metacmd_ID_toggle_filebar = 283;
static i32 fcoder_metacmd_ID_toggle_fps_meter = 284;
static i32 fcoder_metacmd_ID_toggle_fullscreen = 285;
static i32 fcoder_metacmd_ID_toggle_highlight_enclosing_scopes = 286;
static i32 fcoder_metacmd_ID_toggle_highlight_line_at_cursor = 287;
static i32 fcoder_metacmd_ID_toggle_line_numbers = 288;
static i32 fcoder_metacmd_ID_toggle_line_wrap = 289;
static i32 fcoder_metacmd_ID_toggle_mouse = 290;
static i32 fcoder_metacmd_ID_toggle_paren_matching_helper = 291;
static i32 fcoder_metacmd_ID_toggle_relative_numbers = 292;
static i32 fcoder_metacmd_ID_toggle_scrollbars = 293;
static i32 fcoder_metacmd_ID_toggle_show_hex_colors = 294;
static i32 fcoder_metacmd_ID_toggle_show_whitespace = 295;
static i32 fcoder_metacmd_ID_toggle_virtual_whitespace = 296;
static i32 fcoder_metacmd_ID_trim_leading_ws = 297;
static i32 fcoder_metacmd_ID_try_exit = 298;
static i32 fcoder_metacmd_ID_tutorial_maximize = 299;
static i32 fcoder_metacmd_ID_tutorial_minimize = 300;
static i32 fcoder_metacmd_ID_uncomment_line = 301;
static i32 fcoder_metacmd_ID_undo = 302;
static i32 fcoder_metacmd_ID_undo_all_buffers = 303;
static i32 fcoder_metacmd_ID_view_buffer_other_panel = 304;
static i32 fcoder_metacmd_ID_view_jump_list_with_lister = 305;
static i32 fcoder_metacmd_ID_vim_command_mode = 306;
static i32 fcoder_metacmd_ID_vim_dec_buffer_peek = 307;
static i32 fcoder_metacmd_ID_vim_inc_buffer_peek = 308;
static i32 fcoder_metacmd_ID_vim_interactive_open_or_new = 309;
static i32 fcoder_metacmd_ID_vim_jump_lister = 310;
static i32 fcoder_metacmd_ID_vim_list_all_functions_current_buffer_lister = 311;
static i32 fcoder_metacmd_ID_vim_mouse_wheel_scroll = 312;
static i32 fcoder_metacmd_ID_vim_proj_cmd_lister = 313;
static i32 fcoder_metacmd_ID_vim_scoll_buffer_peek_down = 314;
static i32 fcoder_metacmd_ID_vim_scoll_buffer_peek_up = 315;
static i32 fcoder_metacmd_ID_vim_switch_lister = 316;
static i32 fcoder_metacmd_ID_vim_toggle_relative_line_num = 317;
static i32 fcoder_metacmd_ID_vim_toggle_show_buffer_peek = 318;
static i32 fcoder_metacmd_ID_vim_view_input_handler = 319;
static i32 fcoder_metacmd_ID_vs = 320;
static i32 fcoder_metacmd_ID_w = 321;
static i32 fcoder_metacmd_ID_word_complete = 322;
static i32 fcoder_metacmd_ID_word_complete_drop_down = 323;
static i32 fcoder_metacmd_ID_wq = 324;
static i32 fcoder_metacmd_ID_wqa = 325;
static i32 fcoder_metacmd_ID_write_block = 326;
static i32 fcoder_metacmd_ID_write_hack = 327;
static i32 fcoder_metacmd_ID_write_note = 328;
static i32 fcoder_metacmd_ID_write_space = 329;
static i32 fcoder_metacmd_ID_write_text_and_auto_indent = 330;
static i32 fcoder_metacmd_ID_write_text_input = 331;
static i32 fcoder_metacmd_ID_write_todo = 332;
static i32 fcoder_metacmd_ID_write_underscore = 333;
static i32 fcoder_metacmd_ID_write_zero_struct = 334;
static i32 fcoder_metacmd_ID_zbyp_reload_project = 335;
#endif
