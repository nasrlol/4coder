/*
4coder_jumping.cpp - Routines commonly used when writing code to jump to locations and seek through jump lists.
*/

// TOP

#include "4coder_diagnostic_parser.cpp"

function Parsed_Jump
parse_jump_from_buffer_line(Application_Links *app, Arena *arena, Buffer_ID buffer, i64 line, Jump_Flag flags){
 Parsed_Jump jump = parse_jump_location(arena, push_buffer_line(app, arena, buffer, line));
 if(jump.has_rust_arrow && line > 1 && jump.message.size == 0){
  diagnostic_attach_heading(arena, &jump, push_buffer_line(app, arena, buffer, line - 1));
 }
 if(HasFlag(flags, JumpFlag_SkipSubs) && jump.is_sub_jump){ return {}; }
 return jump;
}

// Rust and Odin text diagnostics report one-based Unicode scalar columns. The
// buffer API and 4coder's own search result columns count UTF-8 bytes.
function Buffer_Seek
diagnostic_seek(Application_Links *app, Arena *arena, Buffer_ID buffer, Parsed_Jump jump){
 if(!jump.codepoint_column || jump.location.column <= 1){ return seek_location(jump.location); }
 String_Const_u8 source = push_buffer_line(app, arena, buffer, jump.location.line);
 u64 byte = 0;
 for(i32 column = 1; column < jump.location.column && byte < source.size; ++column){
  byte += utf8_consume(source.str + byte, source.size - byte).inc;
 }
 return seek_line_col(jump.location.line, byte + 1);
}

 ////////////////////////////////

 function b32
 get_jump_buffer(Application_Links *app, Buffer_ID *buffer, Name_Line_Column_Location *location){
 return(open_file(app, buffer, location->file, false, true));
 }

 function b32
 get_jump_buffer(Application_Links *app, Buffer_ID *buffer, ID_Pos_Jump_Location *location, Access_Flag access){
 *buffer = location->buffer_id;
 return(buffer_exists(app, *buffer));
 }

 function b32
 get_jump_buffer(Application_Links *app, Buffer_ID *buffer, ID_Pos_Jump_Location *location){
 return(get_jump_buffer(app, buffer, location, Access_Always));
 }

 function View_ID
 switch_to_existing_view(Application_Links *app, View_ID view, Buffer_ID buffer){
 Buffer_ID current_buffer = view_get_buffer(app, view, Access_Always);
 if (view != 0 || current_buffer != buffer){
 View_ID existing_view = get_first_view_with_buffer(app, buffer);
 if (existing_view != 0){
 view = existing_view;
 }
 }
 return(view);
 }

 function void
 set_view_to_location(Application_Links *app, View_ID view, Buffer_ID buffer, Buffer_Seek seek){
 Buffer_ID current_buffer = view_get_buffer(app, view, Access_Always);
 if (current_buffer != buffer){
 view_set_buffer(app, view, buffer, 0);
 }
 view_set_cursor_and_preferred_x(app, view, seek);
 }

 struct Jump_Landing{
 View_ID view;
 Buffer_ID buffer;
 i64 pos;
 u64 expires_at;
 };

 global Jump_Landing jump_landing;

 function void
 jump_land(Application_Links *app, View_ID view, Buffer_ID buffer, Buffer_Seek seek){
 if(!buffer_exists(app, buffer)){ return; }
 b32 changed_buffer = view_get_buffer(app, view, Access_Always) != buffer;
 if(changed_buffer && !view_set_buffer(app, view, buffer, 0)){ return; }

 Buffer_Cursor target = view_compute_cursor(app, view, seek);
 Rect_f32 region = view_get_buffer_region(app, view);
 Buffer_Point point = view_get_buffer_scroll(app, view).position;
 Text_Layout_ID layout = text_layout_create(app, buffer, region, point);
 Rect_f32 cell = text_layout_character_on_screen(app, layout, target.pos);
 text_layout_free(app, layout);
 b32 visible_y = rect_height(cell) > 0.f && in_range(region.y0, rect_center(cell).y, region.y1);

 view_set_cursor_and_preferred_x(app, view, seek_pos(target.pos));
 if(visible_y || auto_center_after_jumps){
  if(!visible_y){
   // Use the target's visual row, including its offset within a wrapped line.
   cell = view_relative_box_of_pos(app, view, target.line, target.pos);
   cell.x0 += region.x0 - point.pixel_shift.x;
   cell.x1 += region.x0 - point.pixel_shift.x;
   point.line_number = target.line;
   f32 context = Max(0.f, (rect_height(region) - rect_height(cell))/3.f);
   point.pixel_shift.y = cell.y0 - context;
  }
  if(rect_width(cell) <= 0.f || !in_range(region.x0, rect_center(cell).x, region.x1)){
   point.pixel_shift.x = view_get_buffer_scroll(app, view).target.pixel_shift.x;
  }
  // Cursor setters normally scroll near the margins. Keep the viewport that
  // was actually on screen when the target was already visible.
  view_set_buffer_scroll(app, view, {point, point}, SetBufferScroll_NoCursorChange);
 }

 jump_landing = {};
 if(changed_buffer || !visible_y){
  jump_landing = {view, buffer, target.pos, system_now_time() + 300000};
 }
 }

 function void
 draw_jump_landing(Application_Links *app, View_ID view, Buffer_ID buffer,
                   Text_Layout_ID layout, i64 cursor_pos){
 if(view == jump_landing.view && buffer == jump_landing.buffer && cursor_pos == jump_landing.pos){
  u64 now = system_now_time();
  if(now >= jump_landing.expires_at){ return; }
  Rect_f32 cell = text_layout_character_on_screen(app, layout, cursor_pos);
  if(rect_height(cell) > 0.f){
   ARGB_Color accent = fcolor_resolve(fcolor_id(defcolor_pop1));
   draw_rectangle(app, Rf32(rect_range_x(text_layout_region(app, layout)), rect_range_y(cell)),
                  0.f, (accent & 0x00FFFFFF) | 0x38000000);
   // Earlier animation frames can replace the wakeup. Request only the expiry again.
   animate_in_n_milliseconds(app, (u32)((jump_landing.expires_at - now + 999)/1000));
  }
 }
 }

 function void
 jump_to_location(Application_Links *app, View_ID view, Buffer_ID buffer, Buffer_Seek seek){
 view_set_active(app, view);
 jump_land(app, view, buffer, seek);
 if(auto_center_after_jumps){ no_mark_snap_to_cursor(app, view); }
 }

 function void
 jump_to_location(Application_Links *app, View_ID view, Buffer_ID buffer, i64 pos){
 jump_to_location(app, view, buffer, seek_pos(pos));
 }

 function void
 jump_to_location(Application_Links *app, View_ID view, Buffer_ID buffer,
 Name_Line_Column_Location location){
 jump_to_location(app, view, buffer, seek_line_col(location.line, location.column));
 }

 function void
 jump_to_location(Application_Links *app, View_ID view,
 Name_Line_Column_Location location){
 Buffer_ID buffer = 0;
 if (get_jump_buffer(app, &buffer, &location)){
 jump_to_location(app, view, buffer, location);
 }
 }

 function void
 jump_to_location(Application_Links *app, View_ID view, Buffer_ID buffer, ID_Pos_Jump_Location location){
 jump_to_location(app, view, buffer, location.pos);
 }

 function void
 jump_to_location(Application_Links *app, View_ID view, String_Const_u8 location){
 Scratch_Block scratch(app);
 Parsed_Jump jump = parse_jump_location(scratch, location);
 if (jump.success){
 Buffer_ID buffer = 0;
 if(get_jump_buffer(app, &buffer, &jump.location) && is_valid_line(app, buffer, jump.location.line)){
  Buffer_Cursor cursor = buffer_compute_cursor(app, buffer, diagnostic_seek(app, scratch, buffer, jump));
  jump_to_location(app, view, buffer, cursor.pos);
 }
 }
 }

 ////////////////////////////////

 // TODO(allen): rewrite
 static Parsed_Jump
 seek_next_jump_in_buffer(Application_Links *app, Arena *arena,
 Buffer_ID buffer, i64 first_line, Jump_Flag flags, Scan_Direction direction,
 i64 *line_out){
 Assert(direction == 1 || direction == -1);
 Parsed_Jump jump = {};
 i64 line = first_line;
 for (;;){
 if (is_valid_line(app, buffer, line)){
 jump = parse_jump_from_buffer_line(app, arena, buffer, line, flags);
 if (jump.success){
 break;
 }
 line += direction;
 }
 else{
 break;
 }
 }
 if (jump.success){
 *line_out = clamp_bot(line, 0);
 }
 return(jump);
 }

 static ID_Line_Column_Jump_Location
 convert_name_based_to_id_based(Application_Links *app, Name_Line_Column_Location loc){
 ID_Line_Column_Jump_Location result = {};
 Buffer_ID buffer = get_buffer_by_name(app, loc.file, Access_Always);
 if (buffer != 0){
 result.buffer_id = buffer;
 result.line = loc.line;
 result.column = loc.column;
 }
 return(result);
 }

 static Parsed_Jump
 seek_next_jump_in_view(Application_Links *app, Arena *arena, View_ID view, i32 skip_sub_errors, Scan_Direction direction, i64 *line_out){
 i64 cursor_position = view_get_cursor_pos(app, view);
 Buffer_Cursor cursor = view_compute_cursor(app, view, seek_pos(cursor_position));
 i64 line = cursor.line;
 Buffer_ID buffer = view_get_buffer(app, view, Access_Always);
 Parsed_Jump jump = seek_next_jump_in_buffer(app, arena, buffer, line + direction, skip_sub_errors, direction, &line);
 if (jump.success){
 *line_out = line;
 }
 return(jump);
 }

 static b32
 skip_this_jump(ID_Line_Column_Jump_Location prev, ID_Line_Column_Jump_Location jump){
 b32 result = false;
 if (prev.buffer_id != 0 && prev.buffer_id == jump.buffer_id && prev.line == jump.line && prev.column <= jump.column){
 result = true;
 }
 return(result);
 }

 #if 0
 static b32
 advance_cursor_in_jump_view(Application_Links *app, View_ID view, b32 skip_repeats, b32 skip_sub_error, Scan_Direction direction, Name_Line_Column_Location *location_out){
 b32 result = true;

 Name_Line_Column_Location location = {};
 ID_Line_Column_Jump_Location jump = {};
 i64 line = 0;
 i64 colon_index = 0;

 do{
 Arena *scratch = context_get_arena(app);
 Temp_Memory temp = begin_temp(scratch);
 Parsed_Jump parsed_jump = seek_next_jump_in_view(app, scratch, view, skip_sub_error, direction, &line);
 if (parsed_jump.success){
 jump = convert_name_based_to_id_based(app, parsed_jump.location);
 view_set_cursor(app, view, seek_line_char(line, 1), true);
 result = true;
 }
 else{
 jump.buffer_id = 0;
 result = false;
 }
 end_temp(temp);
 }while(skip_repeats && skip_this_jump(prev_location, jump));

 if (result){
 *location_out = location;
 view_set_cursor(app, view, seek_line_char(line, colon_index + 1), true);
 }

 prev_location = jump;

 return(result);
 }

 static b32
 seek_jump_(Application_Links *app, b32 skip_repeats, b32 skip_sub_errors, i32 direction){
 b32 result = false;

 View_ID view = get_view_for_locked_jump_buffer(app);
 if (view != 0){
 Name_Line_Column_Location location = {};
 if (advance_cursor_in_jump_view(app, view, skip_repeats, skip_sub_errors, direction, &location)){
 Buffer_ID buffer = {};
 if (get_jump_buffer(app, &buffer, &location)){
 View_ID target_view = get_active_view(app, Access_Always);
 if (target_view == view){
 change_active_panel(app);
 target_view = get_active_view(app, Access_Always);
 }
 switch_to_existing_view(app, target_view, buffer);
 jump_to_location(app, target_view, buffer, location);
 result = true;
 }
 }
 }

 return(result);
}
#endif

// BOTTOM
