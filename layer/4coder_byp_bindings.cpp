function void
byp_essential_mapping(Mapping *mapping, i64 global_id, i64 file_id, i64 code_id){
    MappingScope();
    SelectMapping(mapping);

    SelectMap(global_id);
    BindCore(startup, CoreCode_Startup);
    BindCore(try_exit, CoreCode_TryExit);
    BindCore(clipboard_record_clip, CoreCode_NewClipboardContents);
    BindMouseWheel(vim_mouse_wheel_scroll);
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
    VimBind(N|MAP, execute_cli_with_output_buffer,               SUB_NasrCtlX, (Ctl|KeyCode_E));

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

function String8
byp_shortcut_key(Arena *arena, u64 key){
    u32 code = (u32)(key & bitmask_8);
    bool shifted = (key & KeyMod_Sft) != 0;
    bool modified = (key & (KeyMod_Ctl|KeyMod_Alt|KeyMod_Cmd|KeyMod_Mnu)) != 0;
    bool printable = code >= KeyCode_A && code <= KeyCode_BackwardSlash && code != KeyCode_Space;
    const char *name = key_code_name[code];
    if (printable && (!modified || code > KeyCode_Z)){
        name = keycode_lut[code + (shifted && !modified ? KeyCode_COUNT : 0)];
    }
    return push_stringf(arena, "%s%s%s%s%s%s", key & KeyMod_Ctl ? "Ctrl+" : "",
                        key & KeyMod_Alt ? "Alt+" : "", key & KeyMod_Cmd ? "Cmd+" : "",
                        key & KeyMod_Mnu ? "Menu+" : "", shifted && (modified || !printable) ? "Shift+" : "", name);
}

function String8
byp_command_shortcuts(Arena *arena, Command_Lister_Status_Rule *rule, Custom_Command_Function *cmd, Command_Trigger_List triggers){
    struct Shortcut{
        Shortcut *next;
        String8 text;
        u32 modes;
    };
    Shortcut *first = 0, *last = 0;
    const u32 all_modes = (1u << VIM_MODE_COUNT) - 1;
    auto add = [&](String8 text, u32 modes){
        for (Shortcut *s = first; s; s = s->next){
            if (string_match(s->text, text)){ s->modes |= modes; return; }
        }
        Shortcut *s = push_array_zero(arena, Shortcut, 1);
        s->text = text;
        s->modes = modes;
        sll_queue_push(first, last, s);
    };

    for (Command_Trigger *t = triggers.first; t; t = t->next){
        Input_Event event = map_trigger_as_event(t);
        bool in_buffer = map_get_binding_recursive(rule->mapping, rule->map_id, &event).custom == cmd;
        if (t->kind != InputEventKind_KeyStroke){
            if (in_buffer){
                String8List parts = {};
                command_trigger_stringize(arena, &parts, t);
                add(string_list_flatten(arena, parts), all_modes);
            }
            continue;
        }
        bool global_binding = map_get_binding_non_recursive(rule->mapping, vars_save_string_lit("keys_global"), &event).custom == cmd;
        u64 key = vim_binding_key(&event);
        for (i32 mode = 0; mode < VIM_MODE_COUNT; ++mode){
            u64 bound = 0;
            if ((mode == VIM_Insert ? in_buffer : global_binding) && !table_read(&vim_maps[mode], key, &bound)){
                add(byp_shortcut_key(arena, key), 1u << mode);
            }
        }
    }

    // Resolve each prefix through the live root map too, including a remapped leader.
    Custom_Command_Function *openers[] = {0, vim_submode_g, vim_submode_z, vim_submode_leader, nasr_vim_submode_ctlx, vim_submode_w};
    static_assert(ArrayCount(openers) == VIM_SUBMODE_COUNT, "Missing Vim prefix command");
    for (i32 mode = 0; mode < VIM_MODE_COUNT; ++mode){
        Table_u64_u64 *root = vim_maps + mode;
        for (i32 sub = SUB_None; sub < VIM_SUBMODE_COUNT; ++sub){
            Table_u64_u64 *map = root + sub*VIM_MODE_COUNT;
            for (u32 i = 0; i < map->slot_count; ++i){
                u64 key = map->keys[i];
                if (key == table_empty_key || key == table_erased_key || map->vals[i] != PtrAsInt(cmd)){ continue; }
                if (sub == SUB_None){
                    add(byp_shortcut_key(arena, key), 1u << mode);
                    continue;
                }
                // Mode-independent controls such as Escape are installed in every prefix map.
                bool universal = true;
                for (i32 other = SUB_None; other < VIM_SUBMODE_COUNT && universal; ++other){
                    u64 bound = 0;
                    universal = table_read(root + other*VIM_MODE_COUNT, key, &bound) && bound == PtrAsInt(cmd);
                }
                if (universal){ continue; }
                for (u32 j = 0; j < root->slot_count; ++j){
                    u64 prefix = root->keys[j];
                    if (prefix == table_empty_key || prefix == table_erased_key || root->vals[j] != PtrAsInt(openers[sub])){ continue; }
                    add(push_stringf(arena, "%S %S", byp_shortcut_key(arena, prefix), byp_shortcut_key(arena, key)), 1u << mode);
                }
            }
        }
    }

    String8List labels = {};
    const char *groups[] = {"", "Normal", "Insert", "Normal/Insert", "Visual", "Normal/Visual", "Insert/Visual", ""};
    for (u32 modes = all_modes; modes > 0; --modes){
        bool started = false;
        for (Shortcut *s = first; s; s = s->next){
            if (s->modes != modes){ continue; }
            if (started){ string_list_push(arena, &labels, str8_lit(", ")); }
            else{
                if (labels.first){ string_list_push(arena, &labels, str8_lit("  |  ")); }
                if (modes != all_modes){ string_list_pushf(arena, &labels, "%s: ", groups[modes]); }
                started = true;
            }
            string_list_push(arena, &labels, s->text);
        }
    }
    return string_list_flatten(arena, labels);
}
