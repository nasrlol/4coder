//~ NOTE(nasr): jump labels (avy / leap style)
// `s` + two characters labels every match on screen, `Leader j` labels the first non-blank of
// every visible line; typing a label jumps there. Matches in the active view nearest the cursor
// get the single-letter labels, other panels come after. Visual and operator motions search
// the active view. Disable labels with `nasr_disable_jump_labels`.

#define NASR_JUMP_MAX 676 // every one- and two-letter label of the alphabet below

struct Nasr_Jump_Target{
 View_ID view;
 i64 pos;
 i64 distance;
 u8 label[2];
 i32 label_len;
};

struct Nasr_Jump_State{
 b32 active;
 i32 count;
 i32 typed_len;
 u8 typed[2];
 Nasr_Jump_Target targets[NASR_JUMP_MAX];
};
global Nasr_Jump_State nasr_jump;

struct Nasr_Jump_Preview{
 View_ID view;
 Buffer_ID buffer;
 Range_i64 range;
};
global Nasr_Jump_Preview nasr_jump_preview;

// home row first, so the nearest matches get the easiest keys
global char nasr_jump_alphabet[] = "asdfghjklqwertyuiopzxcvbnm";
#define NASR_JUMP_ALPHABET ((i32)ArrayCount(nasr_jump_alphabet) - 1)

typedef i32 Nasr_Jump_Kind;
enum{
 NasrJump_Chars,
 NasrJump_Lines,
};

// views outside the active one sort after all of its targets
#define NASR_JUMP_OTHER_VIEW_DISTANCE ((i64)1 << 40)

function i64
nasr_jump_abs(i64 x){
 return(x < 0 ? -x : x);
}

function Range_i64
nasr_view_visible_range(Application_Links *app, View_ID view){
 Buffer_ID buffer = view_get_buffer(app, view, Access_Always);
 Text_Layout_ID layout = text_layout_create(app, buffer, view_get_buffer_region(app, view),
                                            view_get_buffer_scroll(app, view).position);
 Range_i64 result = text_layout_get_visible_range(app, layout);
 text_layout_free(app, layout);
 return result;
}

function void
nasr_jump_add(View_ID view, i64 pos, i64 distance){
 if(nasr_jump.count >= NASR_JUMP_MAX){ return; }
 Nasr_Jump_Target *target = nasr_jump.targets + nasr_jump.count;
 nasr_jump.count += 1;
 block_zero_struct(target);
 target->view = view;
 target->pos = pos;
 target->distance = distance;
}

// NOTE(nasr): smartcase: an uppercase character in the needle makes the search case sensitive
function void
nasr_jump_collect(Application_Links *app, Nasr_Jump_Kind kind, b32 active_only, u8 needle0, u8 needle1){
 nasr_jump.count = 0;
 View_ID active = get_active_view(app, Access_Always);
 b32 case_sensitive = (character_is_upper(needle0) || character_is_upper(needle1));
 if(!case_sensitive){
  needle0 = character_to_lower(needle0);
  needle1 = character_to_lower(needle1);
 }

 for(View_ID view = get_view_next(app, 0, Access_Always); view != 0; view = get_view_next(app, view, Access_Always)){
  b32 is_active = (view == active);
  if(active_only && !is_active){ continue; }

  Buffer_ID buffer = view_get_buffer(app, view, Access_Always);
  Range_i64 visible = nasr_view_visible_range(app, view);
  i64 cursor = view_get_cursor_pos(app, view);
  i64 base = (is_active ? 0 : NASR_JUMP_OTHER_VIEW_DISTANCE);

  if(kind == NasrJump_Chars){
   Scratch_Block scratch(app);
   String_Const_u8 text = push_buffer_range(app, scratch, buffer, visible);
   for(i64 i = 0; i + 1 < (i64)text.size; i += 1){
    u8 a = text.str[i];
    u8 b = text.str[i + 1];
    if(!case_sensitive){
     a = character_to_lower(a);
     b = character_to_lower(b);
    }
    if(a != needle0 || b != needle1){ continue; }
    i64 pos = visible.first + i;
    if(is_active && pos == cursor){ continue; }
    nasr_jump_add(view, pos, base + (is_active ? nasr_jump_abs(pos - cursor) : i));
   }
  }
  else{
   i64 first_line = get_line_number_from_pos(app, buffer, visible.first);
   i64 last_line = get_line_number_from_pos(app, buffer, Max(visible.first, visible.one_past_last - 1));
   i64 cursor_line = get_line_number_from_pos(app, buffer, cursor);
   for(i64 line = first_line; line <= last_line; line += 1){
    if(is_active && line == cursor_line){ continue; }
    i64 pos = get_pos_past_lead_whitespace_from_line_number(app, buffer, line);
    if(pos < visible.first || pos >= visible.one_past_last){ continue; }
    nasr_jump_add(view, pos, base + (is_active ? nasr_jump_abs(line - cursor_line) : line - first_line));
   }
  }
 }
}

// NOTE(nasr): sort by distance (stable, so ties keep buffer order), then hand out labels: as many
// single letters as possible, the remaining letters become prefixes of two-letter labels
function void
nasr_jump_assign_labels(void){
 Nasr_Jump_Target *targets = nasr_jump.targets;
 i32 count = nasr_jump.count;
 for(i32 i = 1; i < count; i += 1){
  Nasr_Jump_Target target = targets[i];
  i32 j = i;
  for(; j > 0 && targets[j - 1].distance > target.distance; j -= 1){
   targets[j] = targets[j - 1];
  }
  targets[j] = target;
 }

 i32 alpha = NASR_JUMP_ALPHABET;
 // k singles leave (alpha - k)*alpha two-letter labels: largest k with k + (alpha - k)*alpha >= count
 i32 singles = (count <= alpha ? count : (alpha*alpha - count)/(alpha - 1));
 for(i32 i = 0; i < count; i += 1){
  Nasr_Jump_Target *target = targets + i;
  if(i < singles){
   target->label[0] = nasr_jump_alphabet[i];
   target->label_len = 1;
  }
  else{
   i32 j = i - singles;
   target->label[0] = nasr_jump_alphabet[singles + j/alpha];
   target->label[1] = nasr_jump_alphabet[j%alpha];
   target->label_len = 2;
  }
 }
}

function b32
nasr_jump_target_matches_typed(Nasr_Jump_Target *target){
 if(target->label_len <= nasr_jump.typed_len){ return false; }
 for(i32 i = 0; i < nasr_jump.typed_len; i += 1){
  if(target->label[i] != nasr_jump.typed[i]){ return false; }
 }
 return true;
}

// Show labels until one target is left.
function Nasr_Jump_Target *
nasr_jump_pick(Application_Links *app){
 if(nasr_jump.count == 0){
  vim_set_bottom_text(string_u8_litexpr("jump: no matches"));
  return 0;
 }
 nasr_jump_assign_labels();
 nasr_jump.typed_len = 0;
 nasr_jump.active = true;

 Nasr_Jump_Target *hit = (nasr_jump.count == 1 ? nasr_jump.targets : 0);
 while(hit == 0){
  u8 c = vim_query_user_key(app, string_u8_litexpr("jump: label"));
  if(c == 0){ break; }

  i32 matches = 0;
  Nasr_Jump_Target *last = 0;
  for(i32 i = 0; i < nasr_jump.count; i += 1){
   Nasr_Jump_Target *target = nasr_jump.targets + i;
   if(nasr_jump_target_matches_typed(target) && target->label[nasr_jump.typed_len] == c){
    matches += 1;
    last = target;
   }
  }
  if(matches == 0){ break; }
  nasr_jump.typed[nasr_jump.typed_len] = c;
  nasr_jump.typed_len += 1;
  if(matches == 1){ hit = last; }
 }
 nasr_jump.active = false;
 return hit;
}

function void
nasr_jump_move(Application_Links *app, Nasr_Jump_Target *hit){
 vim_push_jump(app, hit->view);
 if(hit->view != get_active_view(app, Access_Always)){
  view_set_active(app, hit->view);
 }
 Buffer_ID buffer = view_get_buffer(app, hit->view, Access_Always);
 jump_land(app, hit->view, buffer, seek_pos(hit->pos));
}

function b32
nasr_jump_confirm_edit(Application_Links *app, View_ID view, Buffer_ID buffer, Range_i64 range){
 Scratch_Block scratch(app);
 String_Const_u8 previous_message = push_string_copy(scratch, vim_bot_text.string);
 nasr_jump_preview = {view, buffer, range};
 vim_set_bottom_text(string_u8_litexpr("jump edit: Enter to apply  Esc to cancel"));

 b32 confirmed = false;
 for(;;){
  User_Input input = get_next_input(app, EventProperty_AnyKey,
                                    EventProperty_Escape|EventProperty_MouseButton|EventProperty_ViewActivation);
  if(input.abort){ break; }
  if(input.event.kind == InputEventKind_KeyStroke && input.event.key.code == KeyCode_Return){
   confirmed = true;
   break;
  }
 }
 nasr_jump_preview = {};
 vim_set_bottom_text(previous_message);
 return confirmed;
}

function b32
nasr_jump_2char_inner(Application_Links *app, b32 operator_pending){
 if(def_get_config_b32(vars_save_string_lit("nasr_disable_jump_labels"))){ return false; }
 u8 c0 = vim_query_user_key(app, string_u8_litexpr("jump: "));
 if(c0 == 0){ return false; }
 Scratch_Block scratch(app);
 u8 c1 = vim_query_user_key(app, push_stringf(scratch, "jump: %c", c0));
 if(c1 == 0){ return false; }

 View_ID view = get_active_view(app, Access_Always);
 Buffer_ID buffer = view_get_buffer(app, view, Access_Always);
 i64 origin = view_get_cursor_pos(app, view);
 History_Record_Index history = (operator_pending ? buffer_history_get_current_state_index(app, buffer) : 0);
 nasr_jump_collect(app, NasrJump_Chars, operator_pending || vim_state.mode == VIM_Visual, c0, c1);
 Nasr_Jump_Target *hit = nasr_jump_pick(app);
 if(hit == 0){ return false; }

 if(operator_pending){
  i64 target = hit->pos;
  // An exclusive charwise motion uses exactly the span between the two cursor positions.
  if(def_get_config_b32(vars_save_string_lit("nasr_jump_edit_preview")) &&
     !nasr_jump_confirm_edit(app, view, buffer, Ii64(origin, target))){ return false; }
  if(view != get_active_view(app, Access_Always) || buffer != view_get_buffer(app, view, Access_Always) ||
     origin != view_get_cursor_pos(app, view) || history != buffer_history_get_current_state_index(app, buffer)){
   return false;
  }
  Vim_Motion_Block motion(app, origin);
  vim_state.params.edit_type = EDIT_CharWise;
  vim_state.params.clusivity = VIM_Exclusive;
  jump_land(app, view, buffer, seek_pos(target));
 }else{
  nasr_jump_move(app, hit);
 }
 return true;
}

CUSTOM_COMMAND_SIG(nasr_jump_2char)
CUSTOM_DOC("Jump labels: type two characters, then the label. With a Vim operator, use the active panel and optionally preview the edit before applying it.")
{
 b32 operator_pending = (vim_state.params.request != REQUEST_None);
 if(!nasr_jump_2char_inner(app, operator_pending) && operator_pending){ vim_reset_state(); }
}

CUSTOM_COMMAND_SIG(nasr_jump_line)
CUSTOM_DOC("Jump labels: label the first non-blank character of every visible line, then type a label to jump there.")
{
 if(def_get_config_b32(vars_save_string_lit("nasr_disable_jump_labels"))){ return; }
 nasr_jump_collect(app, NasrJump_Lines, vim_state.mode == VIM_Visual, 0, 0);
 if(Nasr_Jump_Target *hit = nasr_jump_pick(app)){
  nasr_jump_move(app, hit);
 }
}

function void
nasr_draw_jump_edit_preview(Application_Links *app, View_ID view, Buffer_ID buffer, Text_Layout_ID layout){
 if(nasr_jump_preview.view != view || nasr_jump_preview.buffer != buffer){ return; }
 Range_i64 range = range_intersect(nasr_jump_preview.range, text_layout_get_visible_range(app, layout));
 if(range.min < range.max){
  draw_character_block(app, layout, range, 0.f, fcolor_id(defcolor_highlight));
  paint_text_color_fcolor(app, layout, range, fcolor_id(defcolor_at_highlight));
 }
}

// NOTE(nasr): called from the render hook after the text, so the labels sit on top of it
function void
nasr_draw_jump_labels(Application_Links *app, View_ID view, Text_Layout_ID text_layout_id, Face_ID face_id){
 if(!nasr_jump.active){ return; }
 Range_i64 visible = text_layout_get_visible_range(app, text_layout_id);
 for(i32 i = 0; i < nasr_jump.count; i += 1){
  Nasr_Jump_Target *target = nasr_jump.targets + i;
  if(target->view != view || !nasr_jump_target_matches_typed(target)){ continue; }
  if(target->pos < visible.first || target->pos >= visible.one_past_last){ continue; }

  String_Const_u8 rest = SCu8(target->label + nasr_jump.typed_len, target->label_len - nasr_jump.typed_len);
  Rect_f32 rect = text_layout_character_on_screen(app, text_layout_id, target->pos);
  rect.x1 = rect.x0 + Max(rect_width(rect), get_string_advance(app, face_id, rest));
  draw_rectangle_fcolor(app, rect, 2.f, fcolor_id(defcolor_pop1));
  draw_string(app, face_id, rest, rect.p0, fcolor_id(defcolor_back));
 }
}
