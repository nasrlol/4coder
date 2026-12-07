#include <sys/resource.h>
#include <time.h>

static u64
bigfile_cpu_ns(){
    timespec stamp = {};
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &stamp);
    return u64(stamp.tv_sec)*1000000000 + stamp.tv_nsec;
}

CUSTOM_COMMAND_SIG(bigfile_probe){
    View_ID view = get_active_view(app, Access_ReadWriteVisible);
    Buffer_ID buffer = view_get_buffer(app, view, Access_ReadWriteVisible);
    i64 line_count = buffer_get_line_count(app, buffer);
    u64 jump_ns = 0;
    u64 after_jump_insert_ns = 0;
    const i32 jump_count = 3;
    for(i32 i = 0; i < jump_count; i += 1){
        Buffer_Scroll scroll = {};
        scroll.position.line_number = scroll.target.line_number = 1;
        view_set_buffer_scroll(app, view, scroll, SetBufferScroll_NoCursorChange);
        view_set_cursor_and_preferred_x(app, view, seek_pos(0));
        buffer_clear_layout_cache(app, buffer);

        u64 start = bigfile_cpu_ns();
        view_set_cursor_and_preferred_x(app, view, seek_line_col(line_count, 1));
        jump_ns += bigfile_cpu_ns() - start;
        if(view_get_cursor_pos(app, view) != buffer_get_size(app, buffer)){ break; }

        i64 pos = view_get_cursor_pos(app, view);
        start = bigfile_cpu_ns();
        write_text(app, string_u8_litexpr("x"));
        after_jump_insert_ns += bigfile_cpu_ns() - start;
        buffer_replace_range(app, buffer, Ii64(pos, pos + 1), string_u8_empty);
    }
    struct rusage usage = {};
    getrusage(RUSAGE_SELF, &usage);
    fprintf(stderr, "BIGFILE lines=%lld jump_ms=%.6f first_edit_ms=%.6f rss_kib=%ld\n",
            (long long)line_count, double(jump_ns)/jump_count/1e6,
            double(after_jump_insert_ns)/jump_count/1e6, usage.ru_maxrss);

    i64 lines[] = {1, line_count/2, line_count};
    for(i64 line : lines){
        Buffer_Scroll scroll = {};
        scroll.position.line_number = scroll.target.line_number = line;
        view_set_buffer_scroll(app, view, scroll, SetBufferScroll_NoCursorChange);
        i64 pos = get_line_start_pos(app, buffer, line);

        u64 edit_ns = 0;
        u64 layout_ns = 0;
        const i32 warmups = 20;
        const i32 count = 500;
        for(i32 i = 0; i < warmups + count; i += 1){
            view_set_cursor_and_preferred_x(app, view, seek_pos(pos));
            u64 start = bigfile_cpu_ns();
            write_text(app, string_u8_litexpr("x"));
            u64 edit_elapsed = bigfile_cpu_ns() - start;

            Rect_f32 region = view_get_buffer_region(app, view);
            Buffer_Point point = view_get_buffer_scroll(app, view).position;
            start = bigfile_cpu_ns();
            Text_Layout_ID layout = text_layout_create(app, buffer, region, point);
            text_layout_free(app, layout);
            u64 layout_elapsed = bigfile_cpu_ns() - start;
            if(i >= warmups){
                edit_ns += edit_elapsed;
                layout_ns += layout_elapsed;
            }
            buffer_replace_range(app, buffer, Ii64(pos, pos + 1), string_u8_empty);
        }
        fprintf(stderr, "EDIT line=%lld write_us=%.6f layout_us=%.6f\n",
                (long long)line, double(edit_ns)/count/1e3, double(layout_ns)/count/1e3);
    }
    fprintf(stderr, "BIGFILE_DONE\n");
    fflush(stderr);
}
