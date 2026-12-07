#ifndef _4CODER_BYP_CPP

#if OS_WINDOWS
#define SNIPPET_EXPANSION "4coder_byp_snippets.inc"
#endif

#include "4coder_default_include.h"
#include "4coder_byp_token.h"

function Lister_Result vim_run_lister(Application_Links *app, Lister *lister);
// #define run_lister vim_run_lister
#define run_lister default_run_lister

CUSTOM_ID(colors, defcolor_function);
CUSTOM_ID(colors, defcolor_type);
CUSTOM_ID(colors, defcolor_primitive);
CUSTOM_ID(colors, defcolor_macro);
CUSTOM_ID(colors, defcolor_enum);
CUSTOM_ID(colors, defcolor_global);
CUSTOM_ID(colors, defcolor_control);
CUSTOM_ID(colors, defcolor_struct);
CUSTOM_ID(colors, defcolor_non_text);
CUSTOM_ID(colors, nasr_mark_color);
CUSTOM_ID(colors, nasr_cursor_inactive);
CUSTOM_ID(colors, nasr_vim_cursor_insert);
CUSTOM_ID(colors, nasr_vim_cursor_normal);
CUSTOM_ID(colors, nasr_vim_cursor_visual);

CUSTOM_ID(attachment, buffer_nasr_language);

#include "4coder_vimrc.h"
#include "vim/4coder_vim_include.h"

// NOTE(nasr): these replace the stock commands of the same name (the stock definitions were
// removed from layer/custom). Stock code compiled before the layer still binds/calls them.
void write_text_input(struct Application_Links *app);
void project_fkey_command(struct Application_Links *app);
void list_all_locations_of_selection(struct Application_Links *app);

#include "4coder_default_include.cpp"

// NOTE(nasr): Casey's smooth scroll. every scroll lands in exactly `scroll_duration_ms`
// (read at startup) along a cubic bezier that ends at rest. retargeting mid-scroll keeps the
// current velocity, so repeated scrolls chain smoothly instead of restarting from zero.
global f32 nasr_scroll_duration = 0.1f;

struct Nasr_Scroll_State{
    Vec2_f32 velocity;
    f32 time_left;
};

// p and v are the camera's offset and velocity relative to the target (target at 0, at rest)
function void
nasr_cubic_scroll_step(f32 *p, f32 *v, f32 duration, f32 dt){
    f32 t = dt/duration;
    f32 u = 1.f - t;
    f32 b0 = *p;
    f32 b1 = *p + (duration/3.f)*(*v);
    *p = u*u*u*b0 + 3.f*u*u*t*b1;
    *v = (-3.f*u*u*b0 + (3.f*u*u - 6.f*u*t)*b1)/duration;
}

global Face_Description pending_annotation_face;

function Face_ID
byp_get_annotation_face(Application_Links *app){
    local_persist Face_ID face;
    if (pending_annotation_face.font.file_name.size != 0){
        face = try_create_new_face(app, &pending_annotation_face);
        pending_annotation_face = {};
    }
    return face;
}

#include "vim/4coder_vim_include.cpp"

#include "4coder_byp_token.cpp"
#include "4coder_nasr_language.cpp"
#include "4coder_lex_shared.cpp"
#include "4coder_nasr_odin.cpp"
#include "4coder_nasr_rust.cpp"

#include "4coder_byp_build.cpp"
#include "4coder_byp_colors.cpp"
#include "4coder_byp_reformat.cpp"
#include "4coder_byp_commands.cpp"
#include "4coder_byp_tabs.cpp"

#include "4coder_nasr_member_complete.cpp"
#include "4coder_nasr_jump.cpp"
#include "4coder_nasr_direnv.cpp"
#include "4coder_byp_draw.cpp"

#include "4coder_byp_bindings.cpp"
#include "4coder_byp_hooks.cpp"


#if !defined(META_PASS)
#include "generated/managed_id_metadata.cpp"
#endif

void
custom_layer_init(Application_Links *app){
    command_metadata(q_force)->name = "q!";
    command_metadata(q_force)->name_len = sizeof("q!") - 1;
    default_framework_init(app);
    set_all_default_hooks(app);
    set_custom_hook(app, HookID_DeltaRule, nasr_cubic_scroll_delta);
    set_custom_hook_memory_size(app, HookID_DeltaRule, delta_ctx_size(sizeof(Nasr_Scroll_State)));

    vim_buffer_peek_list[ArrayCount(vim_default_peek_list) + 0] = BYP_peek_list[0];
    vim_buffer_peek_list[ArrayCount(vim_default_peek_list) + 1] = BYP_peek_list[1];
    vim_request_vtable[VIM_REQUEST_COUNT + BYP_REQUEST_Title]   = byp_apply_title;

    vim_text_object_vtable[VIM_TEXT_OBJECT_COUNT + BYP_OBJECT_param0] = {',', (Vim_Text_Object_Func *)byp_object_param};
    vim_text_object_vtable[VIM_TEXT_OBJECT_COUNT + BYP_OBJECT_param1] = {';', (Vim_Text_Object_Func *)byp_object_param};
    vim_text_object_vtable[VIM_TEXT_OBJECT_COUNT + BYP_OBJECT_camel0] = {'_', (Vim_Text_Object_Func *)byp_object_camel};
    vim_text_object_vtable[VIM_TEXT_OBJECT_COUNT + BYP_OBJECT_camel1] = {'-', (Vim_Text_Object_Func *)byp_object_camel};
    vim_text_object_vtable[VIM_TEXT_OBJECT_COUNT + NASR_OBJECT_mark]  = {'m', (Vim_Text_Object_Func *)nasr_vim_object_mark};
    vim_init(app);

    set_custom_hook(app, HookID_SaveFile,                 byp_file_save);
    set_custom_hook(app, HookID_BufferRegion,             byp_buffer_region);
    set_custom_hook(app, HookID_RenderCaller,             byp_render_caller);
    set_custom_hook(app, HookID_WholeScreenRenderCaller,  vim_draw_whole_screen);

    set_custom_hook(app, HookID_Tick,                     byp_tick);
    set_custom_hook(app, HookID_NewFile,                  byp_new_file);
    set_custom_hook(app, HookID_BeginBuffer,              byp_begin_buffer);
    set_custom_hook(app, HookID_BufferEditRange,          vim_buffer_edit_range);
    set_custom_hook(app, HookID_ViewChangeBuffer,         vim_view_change_buffer);
    set_custom_hook(app, HookID_ViewEventHandler,         vim_view_input_handler);

    Thread_Context *tctx = get_thread_context(app);
    mapping_init(tctx, &framework_mapping);
    String_ID global_map_id = vars_save_string_lit("keys_global");
    String_ID file_map_id   = vars_save_string_lit("keys_file");
    String_ID code_map_id   = vars_save_string_lit("keys_code");
    byp_essential_mapping(&framework_mapping, global_map_id, file_map_id, code_map_id);
    byp_default_bindings(&framework_mapping, global_map_id, file_map_id, code_map_id);

    vim_default_bindings(app, KeyCode_Space);
    byp_vim_bindings(app);
    command_shortcut_formatter = byp_command_shortcuts;
}

#define _4CODER_BYP_CPP
#endif
