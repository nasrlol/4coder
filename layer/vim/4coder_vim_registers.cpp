
#include "calc.hpp"

global u64 vim_system_clipboard_revision;

function void
vim_update_registers(Application_Links *app){
#if VIM_USE_REIGSTER_BUFFER
 Buffer_ID buffer = buffer_identifier_to_id(app, buffer_identifier(string_u8_litexpr("*registers*")));
 i64 buffer_size = buffer_get_size(app, buffer);

 f32 advance = get_face_metrics(app, get_face_id(app, buffer)).normal_advance;
 i64 max_line_size = i64(rect_width(global_get_screen_rectangle(app))/advance) - 4;
 max_line_size = Max(max_line_size, 30);

 Scratch_Block scratch(app);
 Batch_Edit head = {};
 Batch_Edit *last = &head;

 String_Const_u8 top_text = string_u8_litexpr("Vim Registers\n-+-----------");

 head.edit.range = Ii64(0, top_text.size);
 head.edit.text = top_text;

 i64 total_size = top_text.size;
 foreach(i, ArrayCount(vim_registers.r)){
 Vim_Register *reg = vim_registers.r + i;
 if(reg->flags & REGISTER_Set){
 u8 reg_char = vim_get_register_char(reg);
 i64 size = Min(i64(reg->data.size), max_line_size);
 if(size > 0){ size -= (reg->data.str[size-1] == '\n'); }

 last = (last->next = push_array(scratch, Batch_Edit, 1));
 u8 *str = push_array(scratch, u8, 4);
 str[0] = '\n';
 str[1] = reg_char;
 str[2] = '|';
 str[3] = ' ';

 last->edit.text = SCu8(str, 4);
 last->edit.range = Ii64_size(total_size, 4);
 total_size += 4;

 last = (last->next = push_array(scratch, Batch_Edit, 1));
 last->edit.text = string_substring(reg->data.string, Ii64(0, size));
 last->edit.range = Ii64_size(total_size, size);
 total_size += size;
 if(reg->flags & REGISTER_Updated){
 reg->flags &= (~REGISTER_Updated);
 buffer_post_fade(app, buffer, 0.667f, last->edit.range, fcolor_resolve(fcolor_id(defcolor_cursor)));
 }
 }
 }
 last->next = 0;
 String_Const_u8 blank_string = SCu8(push_array(scratch, u8, total_size+1), total_size+1);
 blank_string.str[total_size] = ' ';
 buffer_replace_range(app, buffer, Ii64(0, buffer_size), blank_string);
 buffer_batch_edit(app, buffer, &head);
 #endif
 }

 function void vim_eval_register(Application_Links *app, Vim_Register *reg){
 reg->data.str[reg->data.size] = 0;
 Scratch_Block scratch(app);
 vim_register_copy(reg, push_stringf(scratch, "%g", EXPR_ParseString(scratch, (char *)reg->data.str)));
 }

 function void
 vim_post_system_register(){
 clipboard_post(0, vim_registers.system.data.string);
 vim_system_clipboard_revision = clipboard0.revision;
 }

 function void
 vim_record_yank(Vim_Register *reg){
 if(reg != &vim_registers.yank){
 vim_register_copy(&vim_registers.yank, reg);
 }
 if(reg == &vim_registers.unnamed && reg->data.size > 0 &&
    vim_register_copy(&vim_registers.system, reg)){
 vim_post_system_register();
 }
 }

 function void
 vim_finish_register_write(Application_Links *app, Vim_Register *reg){
 if(vim_state.params.request == REQUEST_Yank){ vim_record_yank(reg); }
 if(reg == &vim_registers.system){ vim_post_system_register(); }
 else if(reg == &vim_registers.expression && reg->edit_type != EDIT_Block){ vim_eval_register(app, reg); }
 vim_update_registers(app);
 }

 function void vim_push_reg_cycle(Application_Links *app){
 Scratch_Block scratch(app);
 for(i32 i=ArrayCount(vim_registers.cycle)-1; i>0; i--){
 if(vim_registers.cycle[i-1].flags & REGISTER_Set){
 vim_register_copy(&vim_registers.cycle[i], &vim_registers.cycle[i-1]);
 }
 }
 }

 function b32
 vim_store_register_range(Application_Links *app, Buffer_ID buffer, Range_i64 range, Vim_Register *reg){
 if(reg->flags & REGISTER_ReadOnly){
 vim_state.chord_resolved = bitmask_2;
 Scratch_Block scratch(app);
 vim_set_bottom_text(push_stringf(scratch, "Register %c is Read Only", vim_get_register_char(reg)));
 return false;
 }

 u32 append = ((reg->flags & REGISTER_Append) != 0);
 b32 needs_newline = reg->edit_type == EDIT_LineWise &&
                     (range.min == range.max || buffer_get_char(app, buffer, range.max-1) != '\n');
 u64 size = u64(range_size(range)) + append*reg->data.size + needs_newline;

 b32 valid = true;
 if(size >= reg->data.cap){ valid = vim_realloc_string(&reg->data, size); }

 if(!valid){ return false; }

 buffer_read_range(app, buffer, range, reg->data.str + append*reg->data.size);
 if(needs_newline){ reg->data.str[size-1] = '\n'; }
 reg->data.size = size;

 buffer_post_fade(app, buffer, 0.667f, range, fcolor_resolve(fcolor_id(defcolor_paste)));
 reg->flags |= (REGISTER_Set|REGISTER_Updated);
 return true;
 }

 function void
 vim_copy(Application_Links *app, View_ID view, Buffer_ID buffer, Range_i64 range, Vim_Register *reg){
 if(vim_store_register_range(app, buffer, range, reg)){ vim_finish_register_write(app, reg); }
 }

 function b32
 vim_refresh_system_register(Application_Links *app){
 clipboard_update_history_from_system(app, 0);
 if(vim_system_clipboard_revision != clipboard0.revision){
 Vim_Register *reg = &vim_registers.system;
 String_Const_u8 clip = get_clipboard_index(&clipboard0, 0);
 if(!string_match(clip, reg->data.string)){
 if(!vim_register_copy(reg, clip)){ return false; }
 reg->edit_type = clip.size && clip.str[clip.size-1] == '\n' ? EDIT_LineWise : EDIT_CharWise;
 vim_update_registers(app);
 }
 vim_system_clipboard_revision = clipboard0.revision;
 }
 return true;
 }

 function b32
 vim_prepare_paste(Application_Links *app, Vim_Register *reg){
 if((reg == &vim_registers.system && !vim_refresh_system_register(app)) || reg->data.size == 0){
 vim_default_register();
 return false;
 }
 return true;
 }

 function void
 vim_paste(Application_Links *app, View_ID view, Buffer_ID buffer, Vim_Register *reg){
 if(!vim_prepare_paste(app, reg)){ return; }
 if(reg->edit_type == EDIT_Block){ vim_block_paste(app, view, buffer, reg); return; }

 i64 pos = view_get_cursor_pos(app, view);
 buffer_replace_range(app, buffer, Ii64(pos), reg->data.string);
 view_set_mark(app, view, seek_pos(pos));
 i64 cursor_pos = pos + i64(reg->data.size) - (vim_state.mode != VIM_Insert);
 clipboard_place_cursor(app, view, buffer, pos, cursor_pos);

 ARGB_Color argb = fcolor_resolve(fcolor_id(defcolor_paste));
 buffer_post_fade(app, buffer, 0.667f, Ii64_size(pos, reg->data.string.size), argb);

 vim_state.prev_params.selected_reg = vim_state.params.selected_reg;
 vim_default_register();
 }

 function String_Const_u8
 vim_put_text(Arena *arena, String_Const_u8 text, i32 count, String_Const_u8 separator,
              String_Const_u8 prefix, String_Const_u8 suffix){
  if(count == 1 && !prefix.size && !suffix.size){ return text; }
  u64 size = prefix.size + count*text.size + (count-1)*separator.size + suffix.size;
  String_u8 out = Su8(push_array(arena, u8, size), 0, size);
  string_append(&out, prefix);
  for(i32 i = 0; i < count; ++i){
   if(i){ string_append(&out, separator); }
   string_append(&out, text);
  }
  string_append(&out, suffix);
  return out.string;
 }

 // Remove the rectangle from bottom to top. A single-line characterwise put
 // replaces every row. Multi-line and block registers are inserted once at the anchor.
 function i64
 vim_replace_block_selection(Application_Links *app, View_ID view, Buffer_ID buffer, Range_i64 selection,
                             String_Const_u8 row_text){
  i64 first = get_line_number_from_pos(app, buffer, selection.min);
  i64 last = get_line_number_from_pos(app, buffer, selection.max);
  Rect_f32 rect = vim_get_rel_block_rect(app, view, buffer, selection, first);
  f32 advance = rect_height(rect)/Max(i64(1), last-first);
  i64 anchor = selection.min;
  for(i64 line = last; line >= first; --line){
   Range_i64 row = vim_block_line_range(app, view, buffer, first, rect, advance, rect_width(rect), line);
   buffer_replace_range(app, buffer, row, row_text);
   anchor = row.min;
  }
  return anchor;
 }

 function b32
 vim_put_register(Application_Links *app, View_ID view, Buffer_ID buffer, Vim_Register *reg, b32 after, i32 count){
  if(!reg || !vim_prepare_paste(app, reg)){ return false; }
  Scratch_Block scratch(app);
  Vim_Register source = *reg;
  b32 visual = vim_state.mode == VIM_Visual;
  Vim_Edit_Type selection_type = vim_state.params.edit_type;
  i64 pos = view_get_cursor_pos(app, view);
  Range_i64 range = visual ? get_view_range(app, view) : Ii64(pos);
  i64 line = get_line_number_from_pos(app, buffer, range.min);
  i64 last_line = get_line_number_from_pos(app, buffer, range.max);
  b32 whole_lines = visual && selection_type == EDIT_LineWise;
  if(whole_lines){
   range.min = get_line_start_pos(app, buffer, line);
   range.max = Min(buffer_get_size(app, buffer), get_line_end_pos(app, buffer, last_line) + 1);
  }
  if(visual){
   vim_set_prev_visual(app, view);
   // Lowercase p puts the displaced selection in the unnamed register.
   // Preserve the source before that write when pasting from the same register.
   if(after && (range.min < range.max || selection_type == EDIT_Block)){
    if(reg == &vim_registers.unnamed){ source.data.string = push_string_copy(scratch, reg->data.string); }
    if(selection_type == EDIT_Block){
     if(!vim_block_copy(app, view, buffer, range, &vim_registers.unnamed)){ return false; }
    }else{
     vim_registers.unnamed.edit_type = selection_type;
     if(!vim_store_register_range(app, buffer, range, &vim_registers.unnamed)){ return false; }
     vim_update_registers(app);
    }
   }
   vim_state.mode = VIM_Normal;
  }

  History_Group group = history_group_begin(app, buffer);
  String_Const_u8 text = source.data.string;
  b32 block_filled = false;
  if(visual && selection_type == EDIT_Block){
   block_filled = source.edit_type == EDIT_CharWise && string_find_first(text, '\n') == text.size;
   String_Const_u8 row = {};
   if(block_filled){ row = vim_put_text(scratch, text, count, {}, {}, {}); }
   range = Ii64(vim_replace_block_selection(app, view, buffer, range, row));
  }

  i64 start = range.min;
  i64 cursor = start;
  if(source.edit_type == EDIT_Block && !whole_lines){
   if(range.min < range.max){ buffer_replace_range(app, buffer, range, string_u8_empty); }
   view_set_cursor_and_preferred_x(app, view, seek_pos(start));
   vim_block_paste(app, view, buffer, &source, count);
  }else if(!block_filled){
   b32 linewise = whole_lines || source.edit_type == EDIT_LineWise;
   String_Const_u8 separator = {}, prefix = {}, suffix = {};
   if(linewise){
    separator = vim_line_break(app, buffer);
    if(source.edit_type != EDIT_CharWise && text.size && text.str[text.size-1] == '\n'){
     --text.size;
     if(text.size && text.str[text.size-1] == '\r'){ --text.size; }
    }
    if(whole_lines){
     if(range.max > range.min && buffer_get_char(app, buffer, range.max-1) == '\n'){ suffix = separator; }
    }else if(visual && selection_type == EDIT_CharWise){
     prefix = suffix = separator;
    }else if((after || visual) && buffer_get_size(app, buffer) > 0){
     range = Ii64(vim_line_content_end(app, buffer, last_line));
     prefix = separator;
    }else{
     range = Ii64(get_line_start_pos(app, buffer, line));
     suffix = separator;
    }
   }else if(!visual && after){
    i64 end = vim_line_content_end(app, buffer, line);
    range = Ii64(pos < end ? Min(end, view_set_pos_by_character_delta(app, view, pos, 1)) : end);
   }
   String_Const_u8 insert = vim_put_text(scratch, text, count, separator, prefix, suffix);
   buffer_replace_range(app, buffer, range, insert);
   start = range.min + prefix.size;
   cursor = start;
   if(linewise){ cursor = get_pos_past_lead_whitespace(app, buffer, start); }
   else if(insert.size && string_find_first(text, '\n') == text.size){
    cursor = view_set_pos_by_character_delta(app, view, range.min + insert.size, -1);
   }
   buffer_post_fade(app, buffer, 0.667f, Ii64_size(range.min, insert.size), fcolor_resolve(fcolor_id(defcolor_paste)));
  }
  view_set_mark(app, view, seek_pos(start));
  clipboard_place_cursor(app, view, buffer, start, cursor);
  history_group_end(group);
  return true;
 }

 VIM_COMMAND_SIG(vim_select_register){
 vim_is_selecting_register = true;
 u8 c = vim_query_user_key(app, string_u8_litexpr("-- SELECT REGISTER --"));
 vim_is_selecting_register = false;
 if(c == 0){ return; }
 Vim_Register *reg = vim_state.params.selected_reg;
 u32 append = 0;

 if(0){}
 else if(c == '_'){ reg = 0; }
 else if(c == '"'){ reg = &vim_registers.unnamed;      }
 else if(c == '/'){ reg = &vim_registers.search;       }
 else if(c == '.'){ reg = &vim_registers.insert;       }
 else if(c == ':'){ reg = &vim_registers.command;      }
 else if(c == '='){ reg = &vim_registers.expression;   }
 else if(c == '-'){ reg = &vim_registers.small_delete; }
 else if(c == '%'){ reg = &vim_registers.file;         }
 else if(c == '0'){ reg = &vim_registers.yank;         }
 else if(c == '*'){ reg = &vim_registers.system;       }
 else if(c == '+'){ reg = &vim_registers.system;       }
 else if(in_range('1', c, '9'+1)){ reg = &vim_registers.cycle[c-'1']; }
 else if(in_range('a', c, 'z'+1)){ reg = &vim_registers.named[c-'a']; }
 else if(in_range('A', c, 'Z'+1)){ reg = &vim_registers.named[c-'A']; append = REGISTER_Append; }
 else{ return; }

 vim_state.params.selected_reg = reg;
 if(reg){
 reg->flags &= (~REGISTER_Append);
 reg->flags |= append;
 }

 if(vim_state.mode == VIM_Insert){
 if(reg){
 View_ID view = get_active_view(app, Access_ReadVisible);
 Buffer_ID buffer = view_get_buffer(app, view, Access_ReadVisible);
 reg->flags &= (~REGISTER_Append);
 vim_paste(app, view, buffer, reg);
 }
 }else{
 vim_state.chord_resolved = false;
 }
 }

 // TODO(BYP): Be more rigorous in debugging/validating correctness on this
 function void
 vim_process_insert_record(Application_Links *app, Record_Info record, i64 *prev_pos){
 Scratch_Block scratch(app);
 String_u8 *text = &vim_registers.insert.data;
 if(*prev_pos != record.pos_before_edit){
 *prev_pos = record.pos_before_edit;
 text->size = 0;
 }
 *prev_pos = *prev_pos  - record.single_string_backward.size + record.single_string_forward.size;
 text->size = Max(0, i64(text->size) - i64(record.single_string_backward.size));
 u64 next_size = u64(text->size + record.single_string_forward.size);
 if(next_size >= text->cap){ vim_realloc_string(text, next_size); }
 string_append(text, record.single_string_forward);
 }

 function void
 vim_set_insert_register(Application_Links *app){
 View_ID view = get_active_view(app, Access_ReadVisible);
 Buffer_ID buffer = view_get_buffer(app, view, Access_ReadVisible);
 vim_registers.insert.data.size = 0;

 Scratch_Block scratch(app);

 History_Record_Index index = vim_state.insert_index;
 History_Record_Index max_index = buffer_history_get_current_state_index(app, buffer);
 i64 prev_pos = vim_state.insert_cursor.pos;
 for(; index <= max_index; index++){
 Record_Info record = buffer_history_get_record_info(app, buffer, index);
 if(record.error != RecordError_NoError){ continue; }
 if(record.kind == RecordKind_Single){
 vim_process_insert_record(app, record, &prev_pos);
 }
 else if(record.kind == RecordKind_Group){
 foreach(i, record.group_count){
 Record_Info sub_record = buffer_history_get_group_sub_record(app, buffer, index, i);
 if(sub_record.error != RecordError_NoError){ continue; }
 vim_process_insert_record(app, sub_record, &prev_pos);
 }
 }
 }
 vim_state.prev_params.do_insert = true;
 vim_registers.insert.flags &= (~REGISTER_Append);
 vim_registers.insert.flags |= (REGISTER_Set|REGISTER_Updated);
 vim_update_registers(app);

 history_group_end(vim_history_group);
}
