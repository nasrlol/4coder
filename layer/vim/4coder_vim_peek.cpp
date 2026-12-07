struct Vim_Peek_Layout{
 Rect_f32 header, content, border;
};

function Vim_Peek_Layout
vim_peek_layout(Application_Links *app, Rect_f32 panel){
 Rect_f32_Pair header = rect_split_top_bottom(panel, nasr_vim_peek_header_height(app));
 Rect_f32_Pair border = rect_split_top_bottom_neg(header.b, 4.f);
 Vim_Peek_Layout layout = {header.a, rect_split_left_right(border.a, 4.f).b, border.b};
 return layout;
}

struct Vim_Peek_Viewport{
 Buffer_ID buffer;
 Face_ID face;
 f32 width;
 Buffer_Point bottom; // First visible point when the last rendered row touches the border.
};

function Buffer_Point
vim_peek_move(Application_Links *app, Vim_Peek_Viewport vp, Buffer_Point point, f32 pixels){
 f32 y = point.pixel_shift.y + pixels;
 Line_Shift_Vertical shift = buffer_line_shift_y(app, vp.buffer, vp.width, vp.face, point.line_number, y);
 point.line_number = shift.line;
 point.pixel_shift.y = Max(0.f, y - shift.y_delta);
 return point;
}

function Vim_Peek_Viewport
vim_peek_viewport(Application_Links *app, Buffer_ID buffer, Rect_f32 content){
 Vim_Peek_Viewport vp = {};
 vp.buffer = buffer;
 vp.face = get_face_id(app, buffer);
 vp.width = rect_width(content);
 i64 last = buffer_get_line_count(app, buffer);
 f32 last_height = buffer_line_y_difference(app, buffer, vp.width, vp.face, last + 1, last);
 Buffer_Point last_line = {last};
 vp.bottom = vim_peek_move(app, vp, last_line, last_height - rect_height(content));
 return vp;
}

function b32
vim_peek_at_bottom(Buffer_Point point, Buffer_Point bottom){
 return point.line_number > bottom.line_number ||
        (point.line_number == bottom.line_number && point.pixel_shift.y >= bottom.pixel_shift.y);
}

function Buffer_Point
vim_peek_target(Application_Links *app, Vim_Peek_Viewport vp, Vim_Peek_Scroll *scroll){
 Buffer_Point target = scroll->target;
 // A zero line follows appending output in the expanded panel. The collapsed preview starts at the top.
 if(target.line_number == 0){
  if(vim_show_buffer_peek){ return vp.bottom; }
  target.line_number = 1;
 }
 // Resizing, wrapping, or replacing output can invalidate the saved line or its intra-line offset.
 if(target.line_number <= vp.bottom.line_number){
  target = vim_peek_move(app, vp, target, 0.f);
 }
 return vim_peek_at_bottom(target, vp.bottom) ? vp.bottom : target;
}

function void
vim_scroll_peek(Application_Links *app, Rect_f32 content, f32 pixels){
 Vim_Buffer_Peek_Entry *entry = &vim_buffer_peek_list[vim_buffer_peek_index];
 Buffer_ID buffer = buffer_identifier_to_id(app, entry->buffer_id);
 if(!buffer || rect_height(content) <= 0.f || rect_width(content) <= 0.f){ return; }
 Vim_Peek_Viewport vp = vim_peek_viewport(app, buffer, content);
 Vim_Peek_Scroll *scroll = vim_show_buffer_peek ? &entry->expanded : &entry->collapsed;
 Buffer_Point old_target = vim_peek_target(app, vp, scroll);
 Buffer_Point target = vim_peek_move(app, vp, old_target, pixels);
 b32 at_bottom = vim_peek_at_bottom(target, vp.bottom);
 if(at_bottom){ target = vp.bottom; }
 f32 distance = buffer_point_difference(app, buffer, vp.width, vp.face, target, old_target).y;
 scroll->target = target;
 if(at_bottom && vim_show_buffer_peek){ scroll->target.line_number = 0; }
 if(distance != 0.f){
  scroll->offset -= distance;
  scroll->time_left = nasr_scroll_duration;
  animate_in_n_milliseconds(app, 0);
 }
}

function void
vim_scroll_peek_page(Application_Links *app, f32 pages){
 Rect_f32 content = vim_peek_layout(app, vim_get_bottom_rect(app)).content;
 vim_scroll_peek(app, content, pages*rect_height(content));
}

CUSTOM_COMMAND_SIG(vim_mouse_wheel_scroll)
CUSTOM_DOC("Scroll the footer under the pointer or scroll the editor view.")
{
 Rect_f32 panel = vim_get_bottom_rect(app);
 Mouse_State mouse = get_mouse_state(app);
 if(vim_lister_view_id == 0 && rect_contains_point(panel, V2f32(mouse.p))){
  vim_scroll_peek(app, vim_peek_layout(app, panel).content, (f32)mouse.wheel);
 }else{
  mouse_wheel_scroll(app);
 }
}

function Buffer_Point
vim_peek_render_point(Application_Links *app, Vim_Buffer_Peek_Entry *entry, Buffer_ID buffer,
                      Rect_f32 content, f32 dt){
 Vim_Peek_Scroll *scroll = vim_show_buffer_peek ? &entry->expanded : &entry->collapsed;
 Buffer_Point point = {1};
 if(vim_show_buffer_peek || scroll->target.line_number != 0){
  Vim_Peek_Viewport vp = vim_peek_viewport(app, buffer, content);
  point = vim_peek_target(app, vp, scroll);
  if(scroll->time_left <= dt){
   scroll->time_left = scroll->offset = scroll->velocity = 0.f;
  }else{
   if(dt > 0.f){
    nasr_cubic_scroll_step(&scroll->offset, &scroll->velocity, scroll->time_left, dt);
    scroll->time_left -= dt;
   }
   point = vim_peek_move(app, vp, point, scroll->offset);
   if(vim_peek_at_bottom(point, vp.bottom)){ point = vp.bottom; }
   animate_in_n_milliseconds(app, 0);
  }
 }
 // The panel top can be fractional while opening. Snap the final screen origin only.
 point.pixel_shift.y = content.y0 - f32_round32(content.y0 - point.pixel_shift.y);
 return point;
}
