#define MemorySet                 memset
#define MemoryCopy                memcpy
#define CalculateCStringLength    strlen
#define S8Lit(s)                  string_u8_litexpr(s)

 typedef u32 F4_SyntaxFlags;
 enum
 {
 F4_SyntaxFlag_Functions    = (1<<0),
 F4_SyntaxFlag_Macros       = (1<<1),
 F4_SyntaxFlag_Types        = (1<<2),
 F4_SyntaxFlag_Operators    = (1<<3),
 F4_SyntaxFlag_Constants    = (1<<4),
 F4_SyntaxFlag_Literals     = (1<<5),
 F4_SyntaxFlag_Preprocessor = (1<<6),
 F4_SyntaxFlag_Keywords     = (1<<7),
 F4_SyntaxFlag_HighlightAll = (1<<15),
 };
 #define F4_SyntaxFlag_All 0xffffffff

 struct F4_SyntaxOptions
 {
 String8 name;
 F4_SyntaxFlags flags;
 };

 global f32 f4_syntax_flag_transitions[32] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,};
 global F4_SyntaxOptions f4_syntax_opts[] =
 {
 { S8Lit("All"),            F4_SyntaxFlag_All },
 { S8Lit("None"),           0 },
 { S8Lit("Functions Only"), F4_SyntaxFlag_Functions },
 { S8Lit("Macros Only"),    F4_SyntaxFlag_Macros },
 { S8Lit("Function-Likes Only"), F4_SyntaxFlag_Functions | F4_SyntaxFlag_Macros },
 { S8Lit("Types Only"),     F4_SyntaxFlag_Types },
 { S8Lit("Externals Only"), F4_SyntaxFlag_Functions | F4_SyntaxFlag_Macros | F4_SyntaxFlag_Types | F4_SyntaxFlag_Constants },
 };
 global i32 f4_active_syntax_opt_idx = 0;

 function b32
 F4_ARGBIsValid(ARGB_Color color)
 {
 return color != 0xFFaaaaaa;
 }

 internal void
 F4_TickColors(Application_Links *app, Frame_Info frame_info)
 {
 F4_SyntaxOptions opts = f4_syntax_opts[f4_active_syntax_opt_idx];
 for(int i = 0; i < sizeof(F4_SyntaxFlags)*8; i += 1)
 {
 f32 delta = ((f32)!!(opts.flags & (1<<i)) - f4_syntax_flag_transitions[i]) * frame_info.animation_dt * 8.f;
 f4_syntax_flag_transitions[i] += delta;
 if(fabsf(delta) > 0.001f)
 {
 animate_in_n_milliseconds(app, 0);
 }
 }
 }

 CUSTOM_COMMAND_SIG(f4_switch_syntax_option)
 CUSTOM_DOC("Switches the syntax highlighting mode.")
 {
 f4_active_syntax_opt_idx = (f4_active_syntax_opt_idx + 1) % ArrayCount(f4_syntax_opts);
 }

 internal String8
 F4_SyntaxOptionString(void)
 {
 return f4_syntax_opts[f4_active_syntax_opt_idx].name;
 }

 static Rect_f32 global_cursor_rect = {0};
 static Rect_f32 global_mark_rect = {0};
 static Rect_f32 global_last_cursor_rect = {0};
 static Rect_f32 global_last_mark_rect = {0};
 static b32 global_battery_saver = 0;
 enum Cursor_Type
 {
 cursor_none,
 cursor_insert,
 cursor_open_range,
 cursor_close_range,
 };

 function void
 draw_cursor_symbol(Application_Links *app, Rect_f32 rect,
 f32 roundness, f32 thickness,
 ARGB_Color color, Cursor_Type type)
 {
 f32 line_height = rect.y1 - rect.y0;
 f32 bracket_width = 0.5f*line_height;

 if(type == cursor_open_range)
 {
 Rect_f32 start_top, start_side, start_bottom;

 Vec2_f32 start_p = {rect.x0, rect.y0};

 start_top.x0 = start_p.x + thickness;
 start_top.x1 = start_p.x + bracket_width;
 start_top.y0 = start_p.y;
 start_top.y1 = start_p.y + thickness;

 start_bottom.x0 = start_top.x0;
 start_bottom.x1 = start_top.x1;
 start_bottom.y1 = start_p.y + line_height;
 start_bottom.y0 = start_bottom.y1 - thickness;

 start_side.x0 = start_p.x;
 start_side.x1 = start_p.x + thickness;
 start_side.y0 = start_top.y0;
 start_side.y1 = start_bottom.y1;

 draw_rectangle(app, start_top, roundness, color);
 draw_rectangle(app, start_side, roundness, color);

 // draw_rectangle(app, start_bottom, start_color);
 }
 else if(type == cursor_close_range)
 {
 // Both stems start at the insertion gap. The closing foot extends left.
 Rect_f32 end_side = Rf32(rect.x0, rect.y0, rect.x0 + thickness, rect.y1);
 Rect_f32 end_bottom = Rf32(rect.x0 - bracket_width, rect.y1 - thickness, rect.x0, rect.y1);
 draw_rectangle(app, end_bottom, roundness, color);
 draw_rectangle(app, end_side, roundness, color);
 }
 else if(type == cursor_insert)
 {
 Rect_f32 side;
 side.x0 = rect.x0;
 side.x1 = rect.x0 + thickness;
 side.y0 = rect.y0;
 side.y1 = rect.y1;

 draw_rectangle(app, side, roundness, color);
 }
 }

 // The last real destination is the origin of the next motion, even on a reversal.
 struct Nasr_Cursor_Trail{
  View_ID view;
  Buffer_ID buffer;
  u32 frame;
  i64 pos;
  Vec2_f32 center, delta;
  f32 width_scale, opacity;
  Buffer_Point camera;
  Rect_f32 region;
  u64 start_us, duration_us;
 };
 global Nasr_Cursor_Trail nasr_cursor_trail, nasr_mark_trail;

 function void
 nasr_reset_cursor_trails(){
  nasr_cursor_trail = {};
  nasr_mark_trail = {};
 }

 enum Nasr_Cursor_Trail_Mode{
  NasrTrail_Legacy = 1,
  NasrTrail_Directional = 2,
  NasrTrail_Combined = NasrTrail_Legacy | NasrTrail_Directional,
 };

 function Nasr_Cursor_Trail_Mode
 nasr_cursor_trail_mode(){
  if(def_get_config_b32(vars_save_string_lit("combine_cursor_trails"))){ return NasrTrail_Combined; }
  return def_get_config_b32(vars_save_string_lit("use_legacy_cursor_trail")) ? NasrTrail_Legacy : NasrTrail_Directional;
 }

 function u64
 nasr_trail_setting(Application_Links *app, String_ID key, u64 fallback){
  Variable_Handle var = def_get_config_var(key);
  return vars_is_nil(var) ? fallback : vars_u64_from_var(app, var);
 }

 function Rect_f32
 nasr_legacy_interpolate(Application_Links *app, Frame_Info frame_info,
 Rect_f32 *rect, Rect_f32 *last_rect, Rect_f32 target, f32 speed, f32 stretch)
 {
 if(speed <= 0.f)
 {
 *rect = *last_rect = target;
 return target;
 }

 const f32 trail_rate = 40.f*speed; // higher = catches up faster
 f32 t = 1.f - expf(-trail_rate*frame_info.animation_dt);
 f32 y_change = target.y0 - rect->y0;

 rect->x0 += (target.x0 - rect->x0)*t;
 rect->y0 += (target.y0 - rect->y0)*t;
 rect->x1 += (target.x1 - rect->x1)*t;
 rect->y1 += (target.y1 - rect->y1)*t;

 f32 gap = Max(Max(fabsf(target.x0 - rect->x0), fabsf(target.x1 - rect->x1)),
               Max(fabsf(target.y0 - rect->y0), fabsf(target.y1 - rect->y1)));
 if(gap < 0.5f){ *rect = target; }
 else{ animate_in_n_milliseconds(app, 0); }

 Rect_f32 drawn = *rect;
 if(stretch > 0.f)
 {
 drawn.y1 = drawn.y0 + rect_height(*rect)*(1.f + (fabsf(y_change)/30.f)*stretch);
 }
 if(y_change > 0.f){      drawn.y0 = Max(drawn.y0, last_rect->y0); }
 else if(y_change < 0.f){ drawn.y1 = Min(drawn.y1, last_rect->y1); }

 *last_rect = drawn;
 return drawn;
 }

 function void
 nasr_legacy_cursor_trails(Application_Links *app, Frame_Info frame, Rect_f32 view, Range_i64 visible,
                          i64 cursor_pos, i64 mark_pos, Rect_f32 *cursor, Rect_f32 *mark){
  if(!range_contains_inclusive(visible, cursor_pos)){
   f32 width = rect_width(*cursor);
   cursor->x0 = view.x0;
   cursor->x1 = view.x0 + width;
  }
  if(mark_pos > visible.end){
   mark->x0 = 0;
   mark->y0 = mark->y1 = view.y1;
  }
  if(!range_contains_inclusive(visible, mark_pos)){
   f32 width = rect_width(*mark);
   mark->x0 = view.x0;
   mark->x1 = view.x0 + width;
  }

  f32 speed = 0.f, stretch = 0.f;
  if(!global_battery_saver && !def_get_config_b32(vars_save_string_lit("f4_disable_cursor_trails"))){
   speed = (f32)nasr_trail_setting(app, vars_save_string_lit("legacy_cursor_trail_speed_percent"), 100)/100.f;
   if(!def_get_config_b32(vars_save_string_lit("disable_cursor_trail_stretch"))){
    stretch = (f32)nasr_trail_setting(app, vars_save_string_lit("legacy_cursor_trail_stretch_percent"), 100)/100.f;
   }
  }
  nasr_legacy_interpolate(app, frame, &global_cursor_rect, &global_last_cursor_rect, *cursor, speed, stretch);
  nasr_legacy_interpolate(app, frame, &global_mark_rect, &global_last_mark_rect, *mark, speed, stretch);
 }

 // Fill the convex outline once per scanline so translucent edges never overlap.
 function void
 nasr_draw_trail_ribbon(Application_Links *app, Vec2_f32 edge, Vec2_f32 half_span, Vec2_f32 tip, ARGB_Color color){
  Vec2_f32 offset = tip - edge;
  f32 length = sqrtf(offset.x*offset.x + offset.y*offset.y);
  if(length <= 0.f){ return; }
  // Keep the body at cursor thickness. Only the last third (at most one half-span) tapers.
  f32 cap = Min(length/3.f, fabsf(half_span.x) + fabsf(half_span.y));
  Vec2_f32 shoulder = tip - offset*(cap/length);
  Vec2_f32 points[] = {edge - half_span, edge + half_span, shoulder + half_span, tip, shoulder - half_span};
  f32 top = points[0].y, bottom = top;
  for(Vec2_f32 p : points){ top = Min(top, p.y); bottom = Max(bottom, p.y); }
  for(f32 y = ceilf(top - 0.5f); y + 0.5f < bottom; y += 1.f){
   f32 mid = y + 0.5f, left = max_f32, right = -max_f32;
   Vec2_f32 a = points[ArrayCount(points) - 1];
   for(Vec2_f32 b : points){
    if((a.y <= mid && mid < b.y) || (b.y <= mid && mid < a.y)){
     f32 x = lerp(a.x, (mid - a.y)/(b.y - a.y), b.x);
     left = Min(left, x);
     right = Max(right, x);
    }
    a = b;
   }
   if(left < right){ draw_rectangle(app, Rf32(left, y, right, y + 1.f), 0.f, color); }
  }
 }

 function void
 nasr_draw_cursor_trail(Application_Links *app, Nasr_Cursor_Trail *trail, View_ID view, Buffer_ID buffer,
                        Text_Layout_ID layout, i64 pos, Rect_f32 cell, Frame_Info frame, ARGB_Color color, f32 cursor_width = 0.f){
  Rect_f32 region = text_layout_region(app, layout);
  Vec2_f32 center = rect_center(cell);
  Buffer_Point camera = view_get_buffer_scroll(app, view).position;
  b32 visible = rect_width(cell) > 0 && rect_height(cell) > 0 && rect_contains_point(region, center);
  b32 continuous = visible && trail->view == view && trail->buffer == buffer &&
                   (u32)frame.index - trail->frame <= 1 &&
                   camera.line_number == trail->camera.line_number && camera.pixel_shift == trail->camera.pixel_shift &&
                   region.p0 == trail->region.p0 && region.p1 == trail->region.p1;
  if(!continuous || global_battery_saver || ((pos != trail->pos || trail->duration_us) &&
      def_get_config_b32(vars_save_string_lit("f4_disable_cursor_trails")))){
   trail->duration_us = 0;
  }else if(pos != trail->pos){
   Vec2_f32 delta = trail->center - center;
   f32 distance = sqrtf(delta.x*delta.x + delta.y*delta.y);
   f32 unit = get_face_metrics(app, get_face_id(app, buffer)).normal_advance;
   u64 quiet = nasr_trail_setting(app, vars_save_string_lit("cursor_trail_min_distance"), 1);
   u64 snap = nasr_trail_setting(app, vars_save_string_lit("cursor_trail_snap_distance"), 40);
   trail->duration_us = 0;
   if(unit > 0 && distance > unit*quiet + 0.01f && distance <= unit*snap){
    f32 limit = unit*nasr_trail_setting(app, vars_save_string_lit("cursor_trail_length"), 3);
    u64 opacity = nasr_trail_setting(app, vars_save_string_lit("cursor_trail_opacity_percent"), 56);
    if(limit > 0 && opacity > 0){
     trail->opacity = (f32)Min(opacity, 100)/100.f;
     u64 width = nasr_trail_setting(app, vars_save_string_lit("cursor_trail_width_percent"), 100);
     trail->width_scale = (f32)Min(width, 100)/100.f;
     trail->delta = delta*(Min(distance, limit)/distance);
     u64 ms = nasr_trail_setting(app, vars_save_string_lit("cursor_trail_duration_ms"), 75);
     trail->duration_us = 1000*Min(ms, max_u64/1000);
     trail->start_us = system_now_time();
    }
   }
  }else if(center != trail->center){
   trail->duration_us = 0;
  }

  trail->view = visible ? view : 0;
  trail->buffer = buffer;
  trail->frame = (u32)frame.index;
  trail->camera = camera;
  trail->region = region;
  trail->center = center;
  trail->pos = pos;
  if(!trail->duration_us){ return; }
  u64 elapsed = system_now_time() - trail->start_us;
  if(elapsed >= trail->duration_us){ trail->duration_us = 0; return; }
  f32 remaining = 1.f - (f32)elapsed/(f32)trail->duration_us;
  Vec2_f32 delta = trail->delta*remaining;
  Color_Array trail_colors = finalize_color_array(defcolor_cursor_trail);
  Vec4_f32 tint = unpack_color(trail_colors.count ? trail_colors.vals[0] : color);
  tint.a *= trail->opacity*remaining;
  ARGB_Color faded = pack_color(tint);
  if(def_get_config_b32(vars_save_string_lit("disable_cursor_trail_stretch"))){
   draw_rectangle(app, Rf32(cell.p0 + delta, cell.p1 + delta), 1.f, faded);
  }else{
   Vec2_f32 half = (cell.p1 - cell.p0)*0.5f;
   // Vim draws a narrow stem at the insertion point. Keep that anchor, but size
   // the ribbon from the character cell just as for the stock block cursor.
   f32 half_width = cursor_width > 0.f ? 0.5f*cursor_width : half.x;
   b32 side = fabsf(delta.x)*half.y > fabsf(delta.y)*half_width;
   f32 reach = side ? fabsf(delta.x) : fabsf(delta.y);
   f32 radius = side ? half.x : half.y;
   if(reach <= radius || trail->width_scale <= 0.f){ return; }
   Vec2_f32 edge = center;
   if(side){ edge.x += delta.x < 0.f ? -half.x : half.x; }
   else{ edge.y += delta.y < 0.f ? -half.y : half.y; }
   Vec2_f32 span = side ? V2f32(0.f, half.y) : V2f32(half_width, 0.f);
   nasr_draw_trail_ribbon(app, edge, span*trail->width_scale, center + delta, faded);
  }
  animate_in_n_milliseconds(app, 0);
 }

 // NOTE(nasr): a '\t' gets one layout item as wide as the whole tab. With virtual whitespace
 // off, leading tabs are real characters the cursor can sit on, so keep the cell one column wide.
 function void
 nasr_clamp_tab_cell(Application_Links *app, Buffer_ID buffer, i64 pos, Rect_f32 *cell){
 if(buffer_get_char(app, buffer, pos) != '\t'){ return; }
 f32 advance = get_face_metrics(app, get_face_id(app, buffer)).normal_advance;
 if(advance > 0.f && rect_width(*cell) > advance){ cell->x1 = cell->x0 + advance; }
 }

 // Pixel thickness of the cursor's lines (config cursor_thickness); 0 or unset uses mark_thickness.
 function f32
 nasr_cursor_thickness(Application_Links *app, f32 mark_thickness){
 u64 thickness = def_get_config_u64(app, vars_save_string_lit("cursor_thickness"));
 return(thickness == 0 ? mark_thickness : (f32)thickness);
 }

 // Narrow a stock cursor/mark cell to `key` percent of its width, kept at the left edge
 // (the insertion point); 0, unset or >= 100 is the full cell.
 function void
 nasr_apply_width(Application_Links *app, String_Const_u8 key, Rect_f32 *cell){
 u64 percent = def_get_config_u64(app, vars_save_string(key));
 if(percent == 0 || percent >= 100){ return; }
 f32 width = rect_width(*cell)*percent*0.01f;
 cell->x1 = cell->x0 + Max(1.f, width);
 }

 // Center the cursor and mark within the face's glyph area, above the line gap.
 function void
 nasr_apply_cursor_height(Application_Links *app, Buffer_ID buffer, Rect_f32 *cursor, Rect_f32 *mark){
 u64 percent = def_get_config_u64(app, vars_save_string_lit("cursor_height"));
 if(percent == 0){ percent = 100; }
 f32 scale = Min(percent, 100)*0.01f;
 Face_Metrics metrics = get_face_metrics(app, get_face_id(app, buffer));
 f32 glyph_height = metrics.ascent - metrics.descent;
 Rect_f32 *cells[] = {cursor, mark};
 for(Rect_f32 *cell : cells){
  f32 available = Min(glyph_height, rect_height(*cell));
  if(available > 0.f){
   f32 height = available*scale;
   cell->y1 = cell->y0 + available;
   cell->y0 = cell->y1 - height;
  }
 }
 }

 // Shape of a stock cursor/mark: config cursor_style / mark_style =
 // "filled" | "outline" | "bar" | "underline"; anything else uses the default.
 enum Nasr_Stock_Shape{
 NasrShape_Filled,
 NasrShape_Outline,
 NasrShape_Bar,
 NasrShape_Underline,
 };

 function Nasr_Stock_Shape
 nasr_stock_shape(Application_Links *app, char *key, Nasr_Stock_Shape fallback){
 Scratch_Block scratch(app);
 String_Const_u8 name = def_get_config_string(scratch, vars_save_string(SCu8(key)));
 if(string_match(name, string_u8_litexpr("filled"))){    return NasrShape_Filled; }
 if(string_match(name, string_u8_litexpr("outline"))){   return NasrShape_Outline; }
 if(string_match(name, string_u8_litexpr("bar"))){       return NasrShape_Bar; }
 if(string_match(name, string_u8_litexpr("underline"))){ return NasrShape_Underline; }
 return fallback;
 }

 // Inactive views draw a filled shape as its outline, so the focused view stands out.
 function void
 nasr_draw_stock_shape(Application_Links *app, Rect_f32 rect, f32 roundness, f32 thickness,
                       ARGB_Color color, Nasr_Stock_Shape shape, b32 is_active_view){
 if(shape == NasrShape_Filled && !is_active_view){ shape = NasrShape_Outline; }
 switch(shape){
 case NasrShape_Filled:{ draw_rectangle(app, rect, roundness, color); }break;
 case NasrShape_Outline:{ draw_rectangle_outline(app, rect, roundness, thickness, color); }break;
 case NasrShape_Bar:{
 rect.x1 = rect.x0 + Min(rect_width(rect), thickness);
 draw_rectangle(app, rect, roundness, color);
 }break;
 case NasrShape_Underline:{
 rect.y0 = rect.y1 - Min(rect_height(rect), thickness);
 draw_rectangle(app, rect, roundness, color);
 }break;
 }
 }

 // Cursor and mark, each in its own style: use_stock_cursor / use_stock_mark pick the stock
 // look (cursor_style / mark_style shapes, theme cursor/mark colors) over the vim look
 // (bracket symbols, insert bar, glow, vim mode colors). Widths: cursor_width / mark_width
 // (percent of the cell, stock style); line thickness: cursor_thickness / mark_thickness.
 function void
 draw_cursor_and_mark(Application_Links *app, View_ID view_id, b32 is_active_view,
 Buffer_ID buffer, Text_Layout_ID text_layout_id,
 f32 roundness, f32 mark_thickness, Frame_Info frame_info)
 {
 Rect_f32 view_rect = view_get_screen_rect(app, view_id);
 Rect_f32 clip = draw_set_clip(app, view_rect);
 f32 cursor_thickness = nasr_cursor_thickness(app, mark_thickness);
 b32 stock_cursor = def_get_config_b32(vars_save_string_lit("use_stock_cursor"));
 b32 stock_mark   = def_get_config_b32(vars_save_string_lit("use_stock_mark"));

 b32 has_highlight_range = draw_highlight_range(app, view_id, buffer, text_layout_id, roundness);
 if(has_highlight_range){
 draw_set_clip(app, clip);
 return;
 }

 // vim colors
 ARGB_Color cursor_color = 0;
 ARGB_Color mark_color   = fcolor_resolve(fcolor_id(nasr_mark_color));
 if(vim_state.mode == VIM_Normal)      cursor_color = fcolor_resolve(fcolor_id(nasr_vim_cursor_normal));
 else if(vim_state.mode == VIM_Insert) cursor_color = fcolor_resolve(fcolor_id(nasr_vim_cursor_insert));
 else if(vim_state.mode == VIM_Visual){
 cursor_color = fcolor_resolve(fcolor_id(nasr_vim_cursor_visual));
 mark_color   = cursor_color;
 }
 else                                  cursor_color = fcolor_resolve(fcolor_id(defcolor_cursor));
 if(!is_active_view){
 ARGB_Color inactive = fcolor_resolve(fcolor_id(nasr_cursor_inactive));
 cursor_color = inactive;
 mark_color   = inactive;
 }
 mark_color = fcolor_resolve(fcolor_change_alpha(fcolor_argb(mark_color), 0.75f));

 // stock colors
 if(stock_cursor){ cursor_color = fcolor_resolve(fcolor_id(defcolor_cursor, default_cursor_sub_id())); }
 if(stock_mark){   mark_color   = fcolor_resolve(fcolor_id(defcolor_mark)); }

 i64 cursor_pos = view_get_cursor_pos(app, view_id);
 i64 mark_pos   = view_get_mark_pos(app, view_id);
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);

 Cursor_Type cursor_type = (cursor_pos <= mark_pos) ? cursor_open_range : cursor_close_range;
 Cursor_Type mark_type   = (cursor_pos <= mark_pos) ? cursor_close_range : cursor_open_range;
 if(vim_state.mode == VIM_Insert){ cursor_type = cursor_insert; }

 Rect_f32 target_cursor = text_layout_character_on_screen(app, text_layout_id, cursor_pos);
 Rect_f32 target_mark   = text_layout_character_on_screen(app, text_layout_id, mark_pos);
 nasr_clamp_tab_cell(app, buffer, cursor_pos, &target_cursor);
 nasr_clamp_tab_cell(app, buffer, mark_pos, &target_mark);
 nasr_apply_cursor_height(app, buffer, &target_cursor, &target_mark);
 if(stock_cursor){ nasr_apply_width(app, string_u8_litexpr("cursor_width"), &target_cursor); }
 if(stock_mark){   nasr_apply_width(app, string_u8_litexpr("mark_width"), &target_mark); }

 // trails (active view only)
 Nasr_Cursor_Trail_Mode trails = nasr_cursor_trail_mode();
 Rect_f32 cursor_trail = target_cursor;
 Rect_f32 mark_trail   = target_mark;
 if(is_active_view && (trails & NasrTrail_Directional)){
 // a vim symbol trails from its stem; a stock block trails whole
 Rect_f32 stem = target_cursor;
 if(!stock_cursor){ stem.x1 = stem.x0 + Min(rect_width(stem), cursor_thickness); }
 nasr_draw_cursor_trail(app, &nasr_cursor_trail, view_id, buffer, text_layout_id, cursor_pos, stem, frame_info,
                        cursor_color, stock_cursor ? 0.f : rect_width(target_cursor));
 if(mark_pos != cursor_pos){
 stem = target_mark;
 if(!stock_mark){ stem.x1 = stem.x0 + Min(rect_width(stem), mark_thickness); }
 nasr_draw_cursor_trail(app, &nasr_mark_trail, view_id, buffer, text_layout_id, mark_pos, stem, frame_info,
                        mark_color, stock_mark ? 0.f : rect_width(target_mark));
 }else{ nasr_mark_trail.view = 0; }
 }
 b32 legacy = (trails & NasrTrail_Legacy) != 0;
 if(legacy && is_active_view){
 nasr_legacy_cursor_trails(app, frame_info, view_rect, visible_range, cursor_pos, mark_pos, &target_cursor, &target_mark);
 cursor_trail = global_last_cursor_rect;
 mark_trail   = global_last_mark_rect;
 }else if(is_active_view){
 global_last_cursor_rect = global_cursor_rect = target_cursor;
 global_last_mark_rect = global_mark_rect = target_mark;
 }

 // cursor
 if(stock_cursor){
 Nasr_Stock_Shape shape = nasr_stock_shape(app, "cursor_style", NasrShape_Filled);
 if(legacy && is_active_view){ nasr_draw_stock_shape(app, cursor_trail, roundness, cursor_thickness, cursor_color, shape, true); }
 if(!is_active_view || range_contains_inclusive(visible_range, cursor_pos)){
 nasr_draw_stock_shape(app, target_cursor, roundness, cursor_thickness, cursor_color, shape, is_active_view);
 }
 if(is_active_view && shape == NasrShape_Filled){
 paint_text_color_pos(app, text_layout_id, cursor_pos, fcolor_id(defcolor_at_cursor));
 }
 }else{
 if(legacy){ draw_cursor_symbol(app, cursor_trail, roundness, cursor_thickness, cursor_color, cursor_type); }
 draw_cursor_symbol(app, target_cursor, roundness, cursor_thickness, cursor_color, cursor_type);
 for(int glow = 0; glow < 20; ++glow){
 f32 alpha = 0.1f - (glow*0.015f);
 if(alpha <= 0){ break; }
 Rect_f32 glow_rect = target_cursor;
 glow_rect.x0 -= glow;
 glow_rect.y0 -= glow;
 glow_rect.x1 += glow;
 glow_rect.y1 += glow;
 draw_cursor_symbol(app, glow_rect, roundness + glow*0.7f, 2.f,
 fcolor_resolve(fcolor_change_alpha(fcolor_argb(cursor_color), alpha)), cursor_type);
 }
 }

 // mark
 if(stock_mark){
 Nasr_Stock_Shape shape = nasr_stock_shape(app, "mark_style", NasrShape_Outline);
 if(legacy && is_active_view){ nasr_draw_stock_shape(app, mark_trail, roundness, mark_thickness, mark_color, shape, true); }
 // on the cursor's cell a stock mark would only cover the cursor
 b32 under_cursor = (mark_pos == cursor_pos && stock_cursor);
 if(!under_cursor && (!is_active_view || range_contains_inclusive(visible_range, mark_pos))){
 nasr_draw_stock_shape(app, target_mark, roundness, mark_thickness, mark_color, shape, is_active_view);
 }
 // a filled mark hides its character the same way the cursor does
 if(is_active_view && shape == NasrShape_Filled && mark_pos != cursor_pos){
 paint_text_color_pos(app, text_layout_id, mark_pos, fcolor_id(defcolor_at_cursor));
 }
 }else{
 if(legacy){ draw_cursor_symbol(app, mark_trail, roundness, mark_thickness, mark_color, mark_type); }
 draw_cursor_symbol(app, target_mark, roundness, mark_thickness, mark_color, mark_type);
 }

 draw_set_clip(app, clip);
 }

 // NOTE(nasr): selection bar. a thin bar down the left edge of the text region spanning the
 // cursor..mark lines. uses the current cursor and mark rectangles; an
 // off-screen end runs to the edge of the region.
 static void
 F4_HighlightCursorMarkRange(Application_Links *app, View_ID view_id, Text_Layout_ID text_layout_id, Rect_f32 region)
 {
 Rect_f32 clip = draw_set_clip(app, region);
 draw_set_clip(app, rect_intersect(region, clip));

 i64 cursor_pos = view_get_cursor_pos(app, view_id);
 i64 mark_pos   = view_get_mark_pos(app, view_id);
 Range_i64 visible = text_layout_get_visible_range(app, text_layout_id);

 f32 y0 = Min(global_last_cursor_rect.y0, global_last_mark_rect.y0);
 f32 y1 = Max(global_last_cursor_rect.y1, global_last_mark_rect.y1);
 if(Min(cursor_pos, mark_pos) < visible.first){ y0 = region.y0; }
 // NOTE(nasr): the end-of-buffer position equals one_past_last when the end of the file is on
 // screen, so nothing is below the screen then (otherwise the bar ran to the bottom at EOF)
 b32 end_visible = (visible.one_past_last >= buffer_get_size(app, view_get_buffer(app, view_id, Access_Always)));
 if(!end_visible && Max(cursor_pos, mark_pos) >= visible.one_past_last){ y1 = region.y1; }

 draw_rectangle(app, Rf32(region.x0, y0, region.x0 + 4.f, y1), 3.f,
 fcolor_resolve(fcolor_change_alpha(fcolor_id(defcolor_comment), 0.5f)));
 draw_set_clip(app, clip);
 }


 //~ NOTE(rjf): Mark Annotation

 // NOTE(nasr): when the selection starts off-screen, draw the mark's line rotated along the
 // selection bar, between the view edge and the cursor, so you can see where it began.
 function void
 F4_RenderMarkAnnotation(Application_Links *app, View_ID view_id, Buffer_ID buffer,
 Text_Layout_ID text_layout_id, Rect_f32 region)
 {
 ProfileScope(app, "[Fleury] Mark Annotation");

 i64 mark_pos = view_get_mark_pos(app, view_id);
 Range_i64 visible = text_layout_get_visible_range(app, text_layout_id);
 b32 above = (mark_pos < visible.first);
 b32 below = (mark_pos >= visible.one_past_last && visible.one_past_last < buffer_get_size(app, buffer));
 if(!above && !below){ return; }

 Scratch_Block scratch(app);
 i64 line = get_line_number_from_pos(app, buffer, mark_pos);
 String_Const_u8 text = string_skip_chop_whitespace(push_buffer_line(app, scratch, buffer, line));
 if(text.size == 0){ return; }

 Face_ID face_id = byp_get_annotation_face(app);
 Face_Metrics metrics = get_face_metrics(app, face_id);
 f32 span0 = (above ? region.y0 : global_last_cursor_rect.y1);
 f32 span1 = (above ? global_last_cursor_rect.y0 : region.y1);
 if(span1 - span0 < 2.f*metrics.line_height){ return; }

 // NOTE(nasr): with delta (0,1) the glyphs are rotated a quarter turn clockwise and their
 // height extends to the left of the draw point. Drawn along the right edge: on the left it sat on
 // top of the first two columns of every line. The strip behind it keeps it readable over long lines
 f32 text_len = get_string_advance(app, face_id, text);
 Vec2_f32 p = {};
 p.x = region.x1 - 4.f;
 p.y = (above ? span0 + 4.f : Max(span0 + 4.f, span1 - 4.f - text_len));

 Rect_f32 text_clip = Rf32(p.x - metrics.line_height - 4.f, span0, region.x1, span1);
 Rect_f32 clip = draw_set_clip(app, text_clip);
 draw_set_clip(app, rect_intersect(text_clip, clip));
 Rect_f32 strip = Rf32(p.x - metrics.line_height - 2.f, p.y - 2.f, p.x + 2.f, p.y + text_len + 2.f);
 draw_rectangle(app, strip, 0.f, fcolor_resolve(fcolor_id(defcolor_back)));
 ARGB_Color color = fcolor_resolve(fcolor_change_alpha(fcolor_id(defcolor_comment), 0.5f));
 draw_string_oriented(app, face_id, color, text, p, 0, V2f32(0.f, 1.f));
 draw_set_clip(app, clip);
 }



 function void
 nasr_draw_rect(Application_Links *app, Rect_f32 rect, f32 roundness, ARGB_Color color) {
 draw_rectangle(app, rect, roundness, color);
 }


 function void
 vim_draw_visual_mode(Application_Links *app, View_ID view, Buffer_ID buffer, Face_ID face_id, Text_Layout_ID text_layout_id){
 Range_i64 range = get_view_range(app, view);

 ARGB_Color text_color = fcolor_resolve(fcolor_id(defcolor_at_highlight));
 switch(vim_state.params.edit_type){
 case EDIT_Block:{
 Rect_f32 block_rect = vim_get_abs_block_rect(app, view, buffer, text_layout_id, range);
 nasr_draw_rect(app, block_rect, 0.f, fcolor_resolve(fcolor_id(defcolor_highlight)));

 i64 line_min = get_line_number_from_pos(app, buffer, range.min);
 i64 line_max = get_line_number_from_pos(app, buffer, range.max);
 f32 line_advance = rect_height(block_rect)/f32(Max(1, line_max-line_min));
 f32 wid = rect_width(block_rect);

 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 Range_i64 test_range = range_intersect(visible_range, range);
 i64 test_line_min = get_line_number_from_pos(app, buffer, test_range.min);
 i64 test_line_max = get_line_number_from_pos(app, buffer, test_range.max);

 ARGB_Color helper_color = fcolor_resolve(fcolor_id(nasr_vim_cursor_visual));
 for(i64 i=test_line_min; i<=test_line_max; i++){
 if(line_is_valid_and_blank(app, buffer, i) && i != line_min && i != line_max){ continue; }
 Vec2_f32 min_point = block_rect.p0 + V2f32(0, line_advance*(i-line_min));
 Vec2_f32 max_point = min_point + V2f32(wid,0);
 i64 min_pos = view_pos_from_xy(app, view, min_point);
 i64 max_pos = view_pos_from_xy(app, view, max_point);
 paint_text_color(app, text_layout_id, Ii64(min_pos, max_pos), text_color);

 if(!vim_show_block_helper || min_pos == max_pos){ continue; }
 Rect_f32 min_rect = text_layout_character_on_screen(app, text_layout_id, min_pos);
 Rect_f32 max_rect = text_layout_character_on_screen(app, text_layout_id, max_pos-1);
 draw_rectangle(app, rect_split_top_bottom_neg(min_rect, 3.f).b, 3.0f, helper_color);
 draw_rectangle(app, rect_split_top_bottom(max_rect,     3.f).a, 3.0f, helper_color);
 draw_rectangle(app, rect_split_left_right(min_rect,     3.f).a, 3.0f, helper_color);
 draw_rectangle(app, rect_split_left_right_neg(max_rect, 3.f).b, 3.0f, helper_color);
 }
 } break;

 case EDIT_LineWise:{
 range.min = get_line_side_pos_from_pos(app, buffer, range.min, Side_Min);
 range.max = get_line_side_pos_from_pos(app, buffer, range.max, Side_Max) + 1; // highlight newlines

 if(vim_do_full_line){
 Range_i64 line_range = Ii64(get_line_number_from_pos(app, buffer, range.min),
 get_line_number_from_pos(app, buffer, range.max)-1);
 draw_line_highlight(app, text_layout_id, line_range, fcolor_id(defcolor_highlight));
 paint_text_color(app, text_layout_id, range, text_color);
 break;
 }

 // TODO(BYP): There may still be weird edge cases here
 /// Virtual Whitespace handling
 Managed_Scope scope = buffer_get_managed_scope(app, buffer);
 Command_Map_ID *map_id_ptr = scope_attachment(app, scope, buffer_map_id, Command_Map_ID);
 b32 is_code = *map_id_ptr == i64(vars_save_string_lit("keys_code"));
 b32 virtual_enabled = def_get_config_b32(vars_save_string_lit("enable_virtual_whitespace"));
 if((virtual_enabled && is_code) && character_is_whitespace(buffer_get_char(app, buffer, range.min))){
 //range.min = get_pos_past_lead_whitespace(app, buffer, range.min);
 i64 line_end = get_line_end_pos(app, buffer, get_line_number_from_pos(app, buffer, range.min));
 line_end -= (line_end > 0 && buffer_get_char(app, buffer, line_end) == '\n' && buffer_get_char(app, buffer, line_end-1) == '\r');
 i64 non_ws = buffer_seek_character_class_change_1_0(app, buffer, &character_predicate_whitespace, Scan_Forward, range.min);
 range.min = Min(line_end, non_ws);
 }
 // Fall through
 }

 case EDIT_CharWise:{
 if(vim_state.params.edit_type != EDIT_LineWise){ range.max++; }
 draw_character_block(app, text_layout_id, range, 0.f, fcolor_id(defcolor_highlight));
 paint_text_color(app, text_layout_id, range, text_color);
 } break;
 }
 }

 function void
 vim_draw_search_highlight(Application_Links *app, View_ID view, Buffer_ID buffer, Text_Layout_ID text_layout_id, f32 roundness){
 String_u8 *pattern = &vim_registers.search.data;
 if(pattern->size == 0){ return; }
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 i64 buffer_size = buffer_get_size(app, buffer);
 i64 cur_pos = visible_range.min;
 while(cur_pos < visible_range.max){
 i64 new_pos = 0;
 seek_string_forward(app, buffer, cur_pos, 0, pattern->string, &new_pos);
 if(new_pos == 0 || new_pos == buffer_size){ break; }
 else{
 cur_pos = new_pos;
 Rect_f32 rect = text_layout_character_on_screen(app, text_layout_id, cur_pos);
 rect.x1 = rect.x0 + pattern->size*(rect_width(rect));
 nasr_draw_rect(app, rect, roundness, fcolor_resolve(fcolor_id(defcolor_highlight)));
 paint_text_color_fcolor(app, text_layout_id, Ii64_size(cur_pos, pattern->size), fcolor_id(defcolor_at_highlight));
 }
 }
 }

 function void
 vim_draw_cursor(Application_Links *app, View_ID view, b32 is_active_view, Buffer_ID buffer, Text_Layout_ID text_layout_id, f32 roundness, f32 thickness, Frame_Info frame_info = {}){

 if(is_active_view && vim_state.mode == VIM_Visual_Insert){
 if(vim_show_cursor(app)){
 Range_i64 range = get_view_range(app, view);
 Rect_f32 block_rect = vim_get_abs_block_rect(app, view, buffer, text_layout_id, range);

 // TODO(BYP): Could use vim_show_block_helper to have nicer, more precise cursors like in vim_draw_visual_mode
 if(vim_visual_insert_after){
 block_rect.x0 = block_rect.x1 - 2.f;
 }else{
 block_rect.x1 = block_rect.x0 + 2.f;
 }
 nasr_draw_rect(app, block_rect, 1.f, fcolor_resolve(fcolor_id(defcolor_cursor)));
 }
 return;
 }

 // NOTE(nasr): extra cursors at the other insertion points of a multi-line change
 if(is_active_view && nasr_vim_multi.active && nasr_vim_multi.buffer == buffer && vim_show_cursor(app)){
  for(i32 i = 0; i < nasr_vim_multi.count; i += 1){
   if(i == nasr_vim_multi.cursor_index){ continue; }
   Rect_f32 rect = text_layout_character_on_screen(app, text_layout_id, nasr_vim_multi.positions[i]);
   rect.x1 = rect.x0 + 2.f;
   nasr_draw_rect(app, rect, 1.f, fcolor_resolve(fcolor_id(defcolor_cursor)));
  }
 }

 draw_cursor_and_mark(app, view, is_active_view, buffer, text_layout_id, roundness, thickness, frame_info);
 }

 function void
 vim_draw_after_text(Application_Links *app, View_ID view, b32 is_active_view, Buffer_ID buffer, Text_Layout_ID text_layout_id, f32 cursor_roundness, f32 mark_thickness, Frame_Info frame_info = {}){
 if(is_active_view && vim_is_selecting_register && vim_state.mode == VIM_Insert){
 i64 cursor_pos = view_get_cursor_pos(app, view);
 Rect_f32 cursor_rect = text_layout_character_on_screen(app, text_layout_id, cursor_pos);
 nasr_draw_rect(app, cursor_rect, 0.f, fcolor_resolve(fcolor_id(defcolor_back)));
 if(!def_get_config_b32(vars_save_string_lit("highlight_line_at_cursor"))){
 nasr_draw_rect(app, cursor_rect, 0.f, fcolor_resolve(fcolor_id(defcolor_highlight_cursor_line)));
 }
 vim_draw_cursor(app, view, is_active_view, buffer, text_layout_id, cursor_roundness, mark_thickness, frame_info);
 draw_string(app, get_face_id(app, 0), string_u8_litexpr("\""), cursor_rect.p0, fcolor_id(defcolor_text_default));
 }
 }

 function Rect_f32_Pair
 vim_line_number_margin(Application_Links *app, Buffer_ID buffer, Rect_f32 rect, f32 digit_advance){
 i64 line_count = buffer_get_line_count(app, buffer);
 i64 digit_count = digit_count_from_integer(line_count, 10) + i64(vim_relative_numbers != 0);

 f32 margin_width = (f32)digit_count*digit_advance + 6.f;
 Rect_f32_Pair pair = rect_split_left_right(rect, margin_width);
 pair.a = rect_split_left_right(pair.a, 6.f).b;
 pair.b = rect_split_left_right(pair.b, 4.f).b;
 return pair;
 }


 function void
 vim_draw_rel_line_number_margin(Application_Links *app, View_ID view, Buffer_ID buffer, Face_ID face, Text_Layout_ID text_layout_id, Rect_f32 margin){
 Rect_f32 prev_clip = draw_set_clip(app, margin);
 nasr_draw_rect(app, margin, 0.f, fcolor_resolve(fcolor_id(defcolor_line_numbers_back)));

 const i64 cur_line = get_line_number_from_pos(app, buffer, view_get_cursor_pos(app, view));
 const i64 line_count = buffer_get_line_count(app, buffer);

 i64 cur_line_digit_count = digit_count_from_integer(cur_line, 10);
 i64 bot_line_digit_count = digit_count_from_integer(line_count, 10);
 i64 digit_count = Max(cur_line_digit_count+1, bot_line_digit_count);

 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 Buffer_Cursor cursor = view_compute_cursor(app, view, seek_pos(visible_range.first));
 Buffer_Cursor cursor_end = view_compute_cursor(app, view, seek_pos(visible_range.end));
 const i64 first_line_num = cursor.line;
 const i64 one_past_last = cursor_end.line;

 Scratch_Block scratch(app);
 u8 *digit_buffer = push_array(scratch, u8, digit_count);
 String_Const_u8 digit_string = SCu8(digit_buffer, digit_count);
 foreach(i, digit_count){ digit_buffer[i] = ' '; }

 u8 *small_digit = digit_buffer + (digit_count-1) - 1;
 u8 *ptr = small_digit;
 if(cur_line == 0){ *ptr = '0'; }
 else{
 for(u64 X=cur_line; X>0; X/=10){
 *ptr-- = '0' + (X%10);
 }
 }
 small_digit++;

 Range_f32 line_y = text_layout_line_on_screen(app, text_layout_id, cur_line);
 Vec2_f32 p = V2f32(margin.x0, line_y.min);

 // NOTE(BYP): This assumes background is darker than font color
 FColor text_color = fcolor_id(defcolor_line_numbers_text);
 FColor contrast_color = fcolor_blend(text_color, 0.4f, f_white);

 draw_string(app, face, digit_string, p, fcolor_resolve(contrast_color));

 i32 rel_num = 1;
 foreach(i, digit_count-1){ digit_buffer[i] = ' '; }
 digit_buffer[digit_count-1] = '1';

 for(;;){
 i64 bot_line = cur_line+rel_num;
 if(bot_line > one_past_last){ break; }

 for(;;){
 line_y = text_layout_line_on_screen(app, text_layout_id, cur_line+rel_num);
 if(line_y.min != line_y.max){ break; }
 rel_num++;
 }
 p = V2f32(margin.x0, line_y.min);
 draw_string(app, face, digit_string, p, fcolor_resolve(text_color));

 rel_num++;
 ptr = small_digit;
 while(ptr >= digit_buffer){
 if(*ptr == ' '){ *ptr   = '0'; }
 if(*ptr == '9'){ *ptr-- = '0'; }
 else{ (*ptr)++; break; }
 }
 }

 rel_num = 1;
 foreach(i, digit_count-1){ digit_buffer[i] = ' '; }
 digit_buffer[digit_count-1] = '1';

 for(;;){
 i64 top_line = cur_line-rel_num;
 if(top_line < first_line_num){ break; }

 for(;;){
 line_y = text_layout_line_on_screen(app, text_layout_id, cur_line-rel_num);
 if(line_y.min != line_y.max){ break; }
 rel_num++;
 }
 p = V2f32(margin.x0, line_y.min);
 draw_string(app, face, digit_string, p, fcolor_resolve(text_color));

 rel_num++;
 ptr = small_digit;
 while(ptr >= digit_buffer){
 if(*ptr == ' '){ *ptr   = '0'; }
 if(*ptr == '9'){ *ptr-- = '0'; }
 else{ (*ptr)++; break; }
 }
 }
 draw_set_clip(app, prev_clip);
 }

 function void
 vim_draw_line_number_margin(Application_Links *app, View_ID view, Buffer_ID buffer, Face_ID face, Text_Layout_ID text_layout_id, Rect_f32 margin){

 Scratch_Block scratch(app);
 Rect_f32 prev_clip = draw_set_clip(app, margin);
 nasr_draw_rect(app, margin, 0.f, fcolor_resolve(fcolor_id(defcolor_line_numbers_back)));

 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 i64 line_count = buffer_get_line_count(app, buffer);
 i64 digit_count = digit_count_from_integer(line_count, 10);

 u8 *digit_buffer = push_array(scratch, u8, digit_count);
 String_Const_u8 digit_string = SCu8(digit_buffer, digit_count);
 foreach(i, digit_count){ digit_buffer[i] = ' '; }

 i64 cur_line = view_compute_cursor(app, view, seek_pos(visible_range.min)).line;
 i64 end_line = view_compute_cursor(app, view, seek_pos(visible_range.max)).line+1;

 u8 *small_digit = digit_buffer + (digit_count-1) - 1;
 u8 *ptr = small_digit;
 if(cur_line == 0){ *ptr = '0'; }
 else{
 for(u64 X=cur_line; X>0; X/=10){
 *ptr-- = '0' + (X%10);
 }
 }

 Range_f32 line_y = text_layout_line_on_screen(app, text_layout_id, cur_line);
 Vec2_f32 p = V2f32(margin.x0, line_y.min);

 // NOTE(BYP): This assumes background is darker than font color
 FColor text_color = fcolor_id(defcolor_line_numbers_text);
 FColor contrast_color = fcolor_blend(text_color, 0.4f, f_white);

 draw_string(app, face, digit_string, p, fcolor_resolve(contrast_color));

 for(;;){
 if(cur_line > end_line){ break; }

 line_y = text_layout_line_on_screen(app, text_layout_id, cur_line);
 if(line_y.min != line_y.max){
 p = V2f32(margin.x0, line_y.min);
 draw_string(app, face, digit_string, p, fcolor_resolve(text_color));
 }

 cur_line++;
 ptr = small_digit;
 while(ptr >= digit_buffer){
 if(*ptr == ' '){ *ptr   = '0'; }
 if(*ptr == '9'){ *ptr-- = '0'; }
 else{ (*ptr)++; break; }
 }
 }

 draw_set_clip(app, prev_clip);
 }

 function void
 vim_draw_whole_screen(Application_Links *app, Frame_Info frame_info){
 Rect_f32 region = global_get_screen_rectangle(app);
 Vec2_f32 center = rect_center(region);
 draw_set_clip(app, region);

 Face_ID face_id = get_face_id(app, 0);
 Face_Metrics metrics = get_face_metrics(app, face_id);
 f32 line_height = metrics.line_height;
 f32 char_wid = metrics.normal_advance;

 // NOTE(BYP): Drawing the cursor for view transitions
 if(vim_cur_cursor_pos != vim_nxt_cursor_pos){
 Vec2_f32 cursor_dim = V2f32(9.f, (vim_state.mode == VIM_Insert ? 4.f : 18.f));
 Rect_f32 cursor_rect = Rf32_xy_wh(vim_cur_cursor_pos - cursor_dim, cursor_dim);
 u64 cursor_roundness_100 = def_get_config_u64(app, vars_save_string_lit("cursor_roundness"));
 f32 roundness = char_wid*cursor_roundness_100*0.01f;
 nasr_draw_rect(app, cursor_rect, roundness, fcolor_resolve(fcolor_id(defcolor_cursor, default_cursor_sub_id())));
 }

 ARGB_Color back_color = fcolor_resolve(fcolor_id(defcolor_back));

 // NOTE(BYP): Drawing the back of the filebar lister
 Rect_f32 back_rect = vim_get_bottom_rect(app);
 if(vim_cur_filebar_offset > vim_nxt_filebar_offset){
 draw_rectangle(app, back_rect, 0.f, back_color);
 nasr_draw_rect(app, rect_split_top_bottom_neg(back_rect, 4.f).b, 0.f, fcolor_resolve(get_item_margin_color(UIHighlight_Active)));
 }

 draw_rectangle(app, rect_split_top_bottom_neg(region, 2.f*line_height).b, 0.f, back_color);

 Vec2_f32 bot_left = {region.x0 + 4.f, region.y1 - 1.5f*line_height};
 String_Const_u8 bot_string = vim_get_bot_string();

 if(vim_use_bottom_cursor){
 Vec2_f32 p = draw_string(app, face_id, vim_bot_text.string, bot_left, finalize_color(defcolor_text_default, 0));
 if(vim_show_cursor(app)){
 if(vim_bot_text.size){ p.x -= 0.37f*(p.x - bot_left.x)/vim_bot_text.size; }
 draw_string(app, face_id, string_u8_litexpr("|"), p, finalize_color(defcolor_text_default, 0));
 }
 }else{
 draw_string(app, face_id, bot_string, bot_left, finalize_color(defcolor_text_default, 0));
 }

 if(vim_lister_view_id == 0 && rect_height(back_rect) > 0.f){
 Vim_Peek_Layout peek = vim_peek_layout(app, back_rect);
 Vim_Buffer_Peek_Entry *entry = &vim_buffer_peek_list[vim_buffer_peek_index];
 Buffer_Identifier buffer_iden = entry->buffer_id;

 nasr_draw_rect(app, peek.header, 0.f, fcolor_resolve(fcolor_id(defcolor_margin)));
 nasr_draw_rect(app, rect_split_top_bottom(peek.header, 2.f).a, 0.f, fcolor_resolve(get_item_margin_color(UIHighlight_Active)));
 Rect_f32 prev_clip = draw_set_clip(app, peek.header);
 Vec2_f32 p = {peek.header.x0 + 8.f, peek.header.y0 + 4.f};
 draw_string(app, face_id, SCu8((u8 *)buffer_iden.name, buffer_iden.name_len), p, finalize_color(defcolor_text_default, 0));
 draw_set_clip(app, prev_clip);

 Rect_f32 body = back_rect;
 body.y0 = peek.header.y1;
 nasr_draw_rect(app, body, 0.f, back_color);
 nasr_draw_rect(app, peek.border, 0.f, fcolor_resolve(get_item_margin_color(UIHighlight_Active)));
 Buffer_ID buffer = buffer_identifier_to_id(app, buffer_iden);
 if(buffer && rect_width(peek.content) > 0.f && rect_height(peek.content) > 0.f){
 Buffer_Point point = vim_peek_render_point(app, entry, buffer, peek.content, frame_info.animation_dt);
 prev_clip = draw_set_clip(app, peek.content);
 Text_Layout_ID text_layout_id = text_layout_create(app, buffer, peek.content, point);
 Range_i64 visible_range = text_layout_get_visible_range(app, text_layout_id);
 paint_text_color_fcolor(app, text_layout_id, visible_range, fcolor_id(defcolor_text_default));
 paint_fade_ranges(app, text_layout_id, buffer);
 draw_text_layout_default(app, text_layout_id);
 text_layout_free(app, text_layout_id);
 draw_set_clip(app, prev_clip);
 }
 }

 Vec2_f32 bot_right = {region.x1 - 4.f - char_wid*vim_keystroke_text.size, bot_left.y};
 FColor chord_color = fcolor_id(defcolor_vim_chord_unresolved);
 if(vim_state.chord_resolved){
 chord_color = (vim_state.chord_resolved & bit_2 ?  fcolor_id(defcolor_vim_chord_error) : fcolor_id(defcolor_vim_chord_text));
 }
 draw_string(app, face_id, vim_keystroke_text.string, bot_right, chord_color);
}
