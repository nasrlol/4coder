CUSTOM_COMMAND_SIG(nasr_close_other_panels)
CUSTOM_DOC("Close every panel except the active one.")
{
    View_ID keep = get_active_view(app, Access_Always);
    for(;;){
        View_ID v = get_next_view_looped_primary_panels(app, keep, Access_Always);
        if(v == 0 || v == keep){ break; }
        view_close(app, v);
    }
}

function void
byp_essential_mapping(Mapping *mapping, i64 global_id, i64 file_id, i64 code_id){
    MappingScope();
    SelectMapping(mapping);

    SelectMap(global_id);
    BindCore(startup, CoreCode_Startup);
    BindCore(try_exit, CoreCode_TryExit);
    BindCore(clipboard_record_clip, CoreCode_NewClipboardContents);
    BindMouseWheel(mouse_wheel_scroll);
    BindMouseWheel(mouse_wheel_change_face_size, KeyCode_Control);

    SelectMap(file_id);
    ParentMap(global_id);
    BindTextInput(write_text_input);
    BindMouse(click_set_cursor_and_mark, MouseCode_Left);
    BindMouseRelease(click_set_cursor, MouseCode_Left);
    BindCore(click_set_cursor_and_mark, CoreCode_ClickActivateView);
    BindMouseMove(click_set_cursor_if_lbutton);

    SelectMap(code_id);
    ParentMap(file_id);
}

function void
byp_vim_bindings(Application_Links *app){

#define N bit_1
#define I bit_2
#define V bit_3
#define MAP 0
    u32 Ctl = KeyMod_Ctl;
    u32 Sft = KeyMod_Sft;
    u32 Alt = KeyMod_Alt;

    VimBind(N|MAP, vim_line_start,                               (Sft|KeyCode_0));
    VimBind(N|MAP, move_line_up,                                 (Alt|KeyCode_K));
    VimBind(N|MAP, move_line_down,                               (Alt|KeyCode_J));

    VimBind(N|MAP, goto_next_jump,                               (Alt|KeyCode_N));
    VimBind(N|MAP, goto_prev_jump,                               (Alt|Sft|KeyCode_N));
    VimBind(N|MAP, goto_first_jump,                              (Alt|Sft|KeyCode_M));

    VimBind(N|MAP, vim_switch_lister,                            (Alt|Sft|KeyCode_P));
    VimBind(N|MAP, interactive_switch_buffer,                    (Alt|KeyCode_P));

    VimBind(N|MAP, format_all_buffers,                           SUB_Leader, KeyCode_K);
    VimBind(N|MAP, toggle_filebar,                               SUB_Leader, KeyCode_T);
    VimBind(N|MAP, nasr_open_config,                             SUB_Leader, KeyCode_Comma);

    //- panels
    VimBind(N|MAP, open_panel_vsplit,                            (Alt|KeyCode_V));
    VimBind(N|MAP, open_panel_hsplit,                            (Alt|KeyCode_H));
    VimBind(N|MAP, close_panel,                                  (Alt|KeyCode_Q));
    VimBind(N|MAP, swap_panels,                                  (Ctl|KeyCode_P));

    //- tabs
    VimBind(N|MAP, tab_next,                                     SUB_G, KeyCode_T);
    VimBind(N|MAP, tab_prev,                                     SUB_G, (Sft|KeyCode_T));
    VimBind(N|MAP, tab_new,                                      SUB_Leader, KeyCode_N);
    VimBind(N|MAP, tab_close,                                    SUB_Leader, KeyCode_W);

    VimBind(N|V|MAP, open_peek_in_view,                      (Alt|KeyCode_Return));

    VimBind(N|V|MAP, find_divider_up,                        (Ctl|Sft|KeyCode_LeftBracket));
    VimBind(N|V|MAP, find_divider_down,                      (Ctl|Sft|KeyCode_RightBracket));

    VimBind(N|V|MAP, vim_title_case,                          SUB_Leader, (Sft|KeyCode_U));

    VimBind(I|MAP, newline_auto_close_brace,                    KeyCode_Return);
    VimBind(I|MAP, newline_auto_close_brace,                    (Sft|KeyCode_Return));

    VimBind(N|MAP, vim_interactive_open_or_new,                  (Alt|Sft|KeyCode_O));
    VimBind(N|MAP, interactive_open_or_new,                      (Alt|KeyCode_O));

    VimBind(N|MAP, interactive_kill_buffer,                      SUB_Leader, KeyCode_Q);
    VimBind(N|MAP, load_project,                                 (Alt|KeyCode_A));

    VimBind(N|MAP, nasr_goto,                                    SUB_G, KeyCode_D);
    VimBind(N|MAP, nasr_vim_modal_r,                             KeyCode_R);

    //- jump labels, see 4coder_nasr_jump.cpp
    VimBind(N|V|MAP, nasr_jump_2char,                            KeyCode_S);
    VimBind(N|V|MAP, nasr_jump_line,                             SUB_Leader, KeyCode_J);

    //- region editing (cursor <-> mark), see vim/4coder_nasr_vim_multiline.cpp
    VimBind(N|MAP, vim_toggle_macro,                             KeyCode_Q);
    VimBind(N|MAP, vim_play_macro,                               (Sft|KeyCode_2));
    VimBind(N|MAP, nasr_vim_put_lines,                           SUB_G, KeyCode_P);
    VimBind(N|MAP, nasr_vim_swap_objects,                        SUB_G, KeyCode_X);
    VimBind(N|MAP, nasr_vim_sort_lines,                          SUB_G, KeyCode_S);
    VimBind(N|MAP, nasr_vim_sort_lines_by,                       SUB_G, (Sft|KeyCode_S));
    VimBind(N|MAP, nasr_vim_align_char,                          SUB_G, KeyCode_A);
    VimBind(N|MAP, nasr_vim_align_all,                           SUB_G, (Sft|KeyCode_A));
    VimBind(N|MAP, nasr_vim_number_lines,                        SUB_G, (Ctl|KeyCode_A));
    VimBind(N|MAP, nasr_vim_macro_lines_run,                     SUB_G, (Sft|KeyCode_2));
    VimBind(N|MAP, nasr_vim_narrow,                              SUB_Z, KeyCode_N);
    VimBind(N|MAP, nasr_vim_widen,                               SUB_Z, (Sft|KeyCode_N));

    VimBind(N|MAP, jump_to_last_point,                           SUB_Leader, KeyCode_B);
    VimBind(N|V|I|MAP, delete_range,                             (Alt|KeyCode_D));

    VimBind(N|MAP, list_all_functions_all_buffers_lister,        SUB_Leader, KeyCode_F);
    VimBind(N|MAP, list_all_locations,                           (Alt|KeyCode_F));

    VimBind(N|V|MAP, command_lister, (Sft|KeyCode_Semicolon));
    VimBind(N|V|MAP, nasr_vim_submode_ctlx,                          (Ctl|KeyCode_X));
    VimBind(N|MAP, nasr_close_other_panels,                      SUB_NasrCtlX, KeyCode_1);
    VimBind(N|MAP, interactive_kill_buffer,                      SUB_NasrCtlX, KeyCode_K);
    VimBind(N|MAP, interactive_open_or_new,                      SUB_NasrCtlX, (Ctl|KeyCode_F));
    VimBind(N|MAP, save,                                         SUB_NasrCtlX, (Ctl|KeyCode_S));
    VimBind(N|MAP, save_all_dirty_buffers,                       SUB_NasrCtlX, KeyCode_S);
    VimBind(N|MAP, execute_any_cli,                              SUB_NasrCtlX, (Ctl|KeyCode_E));
        VimBind(N|MAP, interactive_kill_buffer,                      SUB_NasrCtlX, KeyCode_K);


#undef I
#undef N
#undef V
#undef MAP
}

function void
byp_default_bindings(Mapping *mapping, i64 global_id, i64 file_id, i64 code_id){
    MappingScope();
    SelectMapping(mapping);

    SelectMap(global_id);

    Bind(project_go_to_root_directory,  KeyCode_H, KeyCode_Control);
    Bind(save_all_dirty_buffers,        KeyCode_S, KeyCode_Control, KeyCode_Shift);

    Bind(build_project,             KeyCode_B, KeyCode_Alt);
    Bind(build_in_build_panel,          KeyCode_M, KeyCode_Alt);
    Bind(close_build_panel,             KeyCode_M, KeyCode_Control);

    Bind(execute_any_cli,               KeyCode_Z, KeyCode_Alt);
    Bind(execute_previous_cli,          KeyCode_Z, KeyCode_Alt, KeyCode_Shift);
    Bind(quick_swap_buffer,             KeyCode_Tab, KeyCode_Control);
    Bind(exit_4coder,                   KeyCode_F4, KeyCode_Alt);

    Bind(project_fkey_command, KeyCode_F1);
    Bind(project_fkey_command, KeyCode_F2);
    Bind(project_fkey_command, KeyCode_F3);
    Bind(project_fkey_command, KeyCode_F4);
    Bind(project_fkey_command, KeyCode_F5);
    Bind(project_fkey_command, KeyCode_F6);
    Bind(project_fkey_command, KeyCode_F7);
    Bind(project_fkey_command, KeyCode_F8);
    Bind(project_fkey_command, KeyCode_F9);
    Bind(project_fkey_command, KeyCode_F10);
    Bind(project_fkey_command, KeyCode_F12);
    Bind(project_fkey_command, KeyCode_F13);
    Bind(project_fkey_command, KeyCode_F14);
    Bind(project_fkey_command, KeyCode_F15);
    Bind(project_fkey_command, KeyCode_F16);

    Bind(toggle_fullscreen, KeyCode_F11);

    Bind(increase_face_size,                            KeyCode_Equal, KeyCode_Control);
    Bind(decrease_face_size,                            KeyCode_Minus, KeyCode_Control);
    Bind(reset_face_size,                           KeyCode_0, KeyCode_Control);
    Bind(vim_proj_cmd_lister,                           KeyCode_X, KeyCode_Alt, KeyCode_Shift);
    Bind(toggle_column_ruler,                      KeyCode_BackwardSlash, KeyCode_Control, KeyCode_Shift);

    Bind(toggle_virtual_whitespace,                     KeyCode_0, KeyCode_Control, KeyCode_Shift);

    SelectMap(file_id);
    ParentMap(global_id);

    Bind(delete_char,                                   KeyCode_Delete);
    Bind(backspace_char,                                KeyCode_Backspace);

    Bind(seek_end_of_line,                              KeyCode_End);
    Bind(right_adjust_view,                             KeyCode_Home);
    Bind(move_up_to_blank_line_end,                     KeyCode_Up, KeyCode_Control);
    Bind(move_down_to_blank_line_end,                   KeyCode_Down, KeyCode_Control);
    Bind(backspace_alpha_numeric_boundary,              KeyCode_Backspace, KeyCode_Control);
    Bind(delete_alpha_numeric_boundary,                 KeyCode_Delete, KeyCode_Control);
    Bind(snipe_backward_whitespace_or_token_boundary,   KeyCode_Backspace, KeyCode_Alt);
    Bind(snipe_forward_whitespace_or_token_boundary,    KeyCode_Delete, KeyCode_Alt);

    Bind(set_mark,                                      KeyCode_Space, KeyCode_Control);

    Bind(snippet_lister,                                KeyCode_J, KeyCode_Control);

    Bind(query_replace,                                 KeyCode_Q, KeyCode_Control);
    Bind(query_replace_identifier,                      KeyCode_Q, KeyCode_Control, KeyCode_Shift);
    Bind(replace_in_range,                              KeyCode_Q, KeyCode_Alt);

    Bind(search_identifier,                             KeyCode_T, KeyCode_Control);

    Bind(paste_and_indent,                              KeyCode_V, KeyCode_Control);

    Bind(cut,                                           KeyCode_X, KeyCode_Control);
    Bind(redo,                                          KeyCode_Y, KeyCode_Control);
    Bind(undo,                                          KeyCode_Z, KeyCode_Control);
    Bind(copy,                                          KeyCode_C, KeyCode_Control);

    Bind(view_jump_list_with_lister,                    KeyCode_Period, KeyCode_Control, KeyCode_Shift);

    SelectMap(code_id);
    ParentMap(file_id);

    Bind(nasr_complete,                                 KeyCode_Tab);
}
