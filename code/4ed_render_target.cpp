/*
 * Mr. 4th Dimention - Allen Webster
 *
 * 10.11.2017
 *
 * Render target function implementations.
 *
 */

// TOP

internal void
draw__begin_new_group(Render_Target *target){
    Render_Group *group = 0;
    if (target->group_last != 0){
        if (target->group_last->vertex_list.vertex_count == 0){
            group = target->group_last;
        }
    }
    if (group == 0){
        group = push_array_zero(&target->arena, Render_Group, 1);
        sll_queue_push(target->group_first, target->group_last, group);
    }
    group->face_id = target->current_face_id;
    group->clip_box = target->current_clip_box;
}

internal Render_Vertex_Array_Node*
draw__extend_group_vertex_memory(Arena *arena, Render_Vertex_List *list, i32 size){
    Render_Vertex_Array_Node *node = push_array_zero(arena, Render_Vertex_Array_Node, 1);
    sll_queue_push(list->first, list->last, node);
    node->vertices = push_array(arena, Render_Vertex, size);
    node->vertex_max = size;
    return(node);
}

internal Render_Vertex*
draw__reserve_quad(Render_Target *target){
    if (target->group_last == 0){
        draw__begin_new_group(target);
    }
    Render_Vertex_List *list = &target->group_last->vertex_list;
    Render_Vertex_Array_Node *last = list->last;
    const i32 quad_vertices = 6;
    if (last == 0 || last->vertex_max - last->vertex_count < quad_vertices){
        i32 capacity = (last == 0 ? 144 : last->vertex_max*2);
        last = draw__extend_group_vertex_memory(&target->arena, list, capacity);
    }
    Render_Vertex *vertices = last->vertices + last->vertex_count;
    last->vertex_count += quad_vertices;
    list->vertex_count += quad_vertices;
    return(vertices);
}

internal void
draw__set_face_id(Render_Target *target, Face_ID face_id){
    if (target->current_face_id != face_id){
        if (target->current_face_id != 0){
            target->current_face_id = face_id;
            draw__begin_new_group(target);
        }
        else{
            target->current_face_id = face_id;
            for (Render_Group *group = target->group_first;
                 group != 0;
                 group = group->next){
                group->face_id = face_id;
            }
        }
    }
}

////////////////////////////////

internal Rect_f32
draw_set_clip(Render_Target *target, Rect_f32 clip_box){
    Rect_f32 result = target->current_clip_box;
    if (target->current_clip_box != clip_box){
        target->current_clip_box = clip_box;
        draw__begin_new_group(target);
    }
    return(result);
}

internal void
begin_frame(Render_Target *target, void *font_set){
    // The first allocation is a render group. Reuse its arena chunk across
    // frames and release any additional chunks needed by unusually large frames.
    Arena *arena = &target->arena;
    Cursor_Node *chunk = arena->cursor_node;
    if (chunk != 0){
        while (chunk->prev != 0){
            Cursor_Node *prev = chunk->prev;
            base_free(arena->base_allocator, chunk);
            chunk = prev;
        }
        linalloc_clear(&chunk->cursor);
        arena->cursor_node = chunk;
    }
    target->group_first = 0;
    target->group_last = 0;
    target->current_face_id = 0;
    target->current_clip_box = Rf32(0, 0, (f32)target->width, (f32)target->height);
    target->font_set = font_set;
}

internal void
begin_render_section(Render_Target *target, i32 frame_index, f32 literal_dt, f32 animation_dt){
    target->frame_index = frame_index;
    target->literal_dt = literal_dt;
    target->animation_dt = animation_dt;
}

internal void
end_render_section(Render_Target *target){
}

////////////////////////////////

internal void
draw_rectangle_outline(Render_Target *target, Rect_f32 rect, f32 roundness, f32 thickness, u32 color){
    
    if ( rect_overlap(rect, target->current_clip_box) ) {
            
        if (roundness < epsilon_f32){
            roundness = 0.f;
        }
        thickness = clamp_bot(1.f, thickness);
        f32 half_thickness = thickness*0.5f;
        
        Vec2_f32 center = rect_center(rect);
        Vec3_f32 uvw = V3f32(center.x, center.y, roundness);
        Render_Vertex *vertices = draw__reserve_quad(target);
        vertices[0] = {V2f32(rect.x0, rect.y0), uvw, color, half_thickness};
        vertices[1] = {V2f32(rect.x1, rect.y0), uvw, color, half_thickness};
        vertices[2] = {V2f32(rect.x0, rect.y1), uvw, color, half_thickness};
        vertices[3] = vertices[1];
        vertices[4] = vertices[2];
        vertices[5] = {V2f32(rect.x1, rect.y1), uvw, color, half_thickness};
    }
}

internal void
draw_rectangle(Render_Target *target, Rect_f32 rect, f32 roundness, u32 color){
    Vec2_f32 dim = rect_dim(rect);
    draw_rectangle_outline(target, rect, roundness, Max(dim.x, dim.y), color);
}

internal void
draw_font_glyph(Render_Target *target, Face *face, u32 codepoint, Vec2_f32 p,
                ARGB_Color color, Glyph_Flag flags, Vec2_f32 x_axis){
    draw__set_face_id(target, face->id);
    
    u16 glyph_index = 0;
    if (!codepoint_index_map_read(&face->advance_map.codepoint_to_index,
                                  codepoint, &glyph_index)){
        glyph_index = 0;
    }
    Glyph_Bounds bounds = face->bounds[glyph_index];
    // Whitespace and other empty bitmaps still advance the text cursor.
    if (bounds.xy_off.x0 == bounds.xy_off.x1 || bounds.xy_off.y0 == bounds.xy_off.y1){
        return;
    }

    Vec2_f32 y_axis = V2f32(-x_axis.y, x_axis.x);
    Vec2_f32 x_min = bounds.xy_off.x0*x_axis;
    Vec2_f32 x_max = bounds.xy_off.x1*x_axis;
    Vec2_f32 y_min = bounds.xy_off.y0*y_axis;
    Vec2_f32 y_max = bounds.xy_off.y1*y_axis;
    Vec2_f32 p_x_min = p + x_min;
    Vec2_f32 p_x_max = p + x_max;
    Vec2_f32 p0 = p_x_min + y_min;
    Vec2_f32 p1 = p_x_max + y_min;
    Vec2_f32 p2 = p_x_min + y_max;
    Vec2_f32 p5 = p_x_max + y_max;

    // Glyphs may be rotated, so clip against their four corners.
    Rect_f32 clip = target->current_clip_box;
    if (rect_contains_point(clip, p0) || rect_contains_point(clip, p1) ||
        rect_contains_point(clip, p2) || rect_contains_point(clip, p5)){
        Rect_f32 uv = bounds.uv;
        Render_Vertex *vertices = draw__reserve_quad(target);
        vertices[0] = {p0, V3f32(uv.x0, uv.y0, bounds.w), color, 0.f};
        vertices[1] = {p1, V3f32(uv.x1, uv.y0, bounds.w), color, 0.f};
        vertices[2] = {p2, V3f32(uv.x0, uv.y1, bounds.w), color, 0.f};
        vertices[3] = vertices[1];
        vertices[4] = vertices[2];
        vertices[5] = {p5, V3f32(uv.x1, uv.y1, bounds.w), color, 0.f};
    }
}

////////////////////////////////

internal Vec2_f32
floor32(Vec2_f32 point){
    point.x = f32_floor32(point.x);
    point.y = f32_floor32(point.y);
    return(point);
}

internal f32
draw_string(Render_Target *target, Face *face, String_Const_u8 string, Vec2_f32 point,
            ARGB_Color color, u32 flags, Vec2_f32 delta){
    f32 total_delta = 0.f;
    if (face != 0){
        point = floor32(point);
        
        f32 byte_advance = face->metrics.byte_advance;
        f32 *byte_sub_advances = face->metrics.byte_sub_advances;
        
        u8 *str = (u8*)string.str;
        u8 *str_end = str + string.size;
        
        Translation_State tran = {};
        Translation_Emits emits = {};
        
        for (u32 i = 0; str < str_end; ++str, ++i){
            translating_fully_process_byte(&tran, *str, i, (i32)string.size, &emits);
            
            for (TRANSLATION_DECL_EMIT_LOOP(J, emits)){
                TRANSLATION_DECL_GET_STEP(step, behavior, J, emits);
                
                if (behavior.do_codepoint_advance){
                    u32 codepoint = step.value;
                    if (color != 0){
                        u32 draw_codepoint = step.value;
                        if (draw_codepoint == '\t'){
                            draw_codepoint = ' ';
                        }
                        draw_font_glyph(target, face, draw_codepoint, point, color, flags, delta);
                    }
                    local_const f32 internal_tab_width = 4.f;
                    f32 d = font_get_glyph_advance(&face->advance_map, &face->metrics, codepoint, internal_tab_width);
                    point += d*delta;
                    total_delta += d;
                }
                else if (behavior.do_number_advance){
                    u8 n = (u8)(step.value);
                    if (color != 0){
                        u8 cs[3];
                        cs[0] = '\\';
                        u8 nh = (n >> 4);
                        u8 nl = (n & 0xF);
                        u8 ch = '0' + nh;
                        u8 cl = '0' + nl;
                        if (nh > 0x9){
                            ch = ('A' - 0xA) + nh;
                        }
                        if (nl > 0x9){
                            cl = ('A' - 0xA) + nl;
                        }
                        cs[1] = ch;
                        cs[2] = cl;
                        
                        Vec2_f32 pp = point;
                        for (u32 j = 0; j < 3; ++j){
                            draw_font_glyph(target, face, cs[j], pp, color, flags, delta);
                            pp += delta*byte_sub_advances[j];
                        }
                    }
                    point += byte_advance*delta;
                    total_delta += byte_advance;
                }
            }
        }
    }
    
    return(total_delta);
}

internal f32
draw_string(Render_Target *target, Face *face, String_Const_u8 string, Vec2_f32 point, u32 color){
    return(draw_string(target, face, string, point, color, 0, V2f32(1.f, 0.f)));
}

internal f32
draw_string(Render_Target *target, Face *face, u8 *str, Vec2_f32 point, u32 color, u32 flags, Vec2_f32 delta){
    return(draw_string(target, face, SCu8(str), point, color, flags, delta));
}

internal f32
draw_string(Render_Target *target, Face *face, u8 *str, Vec2_f32 point, u32 color){
    return(draw_string(target, face, SCu8(str), point, color, 0, V2f32(1.f, 0.f)));
}

internal f32
font_string_width(Render_Target *target, Face *face, String_Const_u8 str){
    return(draw_string(target, face, str, V2f32(0, 0), 0, 0, V2f32(0, 0)));
}

internal f32
font_string_width(Render_Target *target, Face *face, u8 *str){
    return(draw_string(target, face, SCu8(str), V2f32(0, 0), 0, 0, V2f32(0, 0)));
}

// BOTTOM

