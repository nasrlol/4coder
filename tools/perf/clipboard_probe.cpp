// Include after the Vim implementation in a temporary Linux custom build.
#include <sys/resource.h>
#include <time.h>

static u64
clipboard_probe_cpu_ns(){
    struct timespec time = {};
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &time);
    return u64(time.tv_sec)*1000000000 + time.tv_nsec;
}

CUSTOM_COMMAND_SIG(clipboard_probe){
    Scratch_Block scratch(app);
    const i32 sizes[] = {64, 65536, 1048576};
    const i32 refresh_counts[] = {200000, 4096, 384};
    for(i32 sample = 0; sample < ArrayCount(sizes); sample += 1){
        const i32 size = sizes[sample];
        const i32 count = refresh_counts[sample];
        u8 *bytes = push_array(scratch, u8, size);
        for(i32 i = 0; i < size; i += 1){ bytes[i] = 'a' + i%23; }
        clipboard_clear(0);
        clipboard_post(0, string_u8_litexpr("older"));
        clipboard_post(0, SCu8(bytes, size));
        for(i32 warm = 0; warm < 96; warm += 1){ clipboard_update_history_from_system(app, 0); }

        u32 original_index = clipboard0.clip_index;
        u64 start = clipboard_probe_cpu_ns();
        for(i32 i = 0; i < count; i += 1){ clipboard_update_history_from_system(app, 0); }
        u64 elapsed = clipboard_probe_cpu_ns() - start;
        struct rusage usage = {};
        getrusage(RUSAGE_SELF, &usage);
        fprintf(stderr, "CLIPBENCH bytes=%d n=%d cpu_ns_per_op=%.3f history_writes=%u rss_kib=%ld\n",
                size, count, double(elapsed)/count, clipboard0.clip_index-original_index, usage.ru_maxrss);
    }

    View_ID view = get_active_view(app, Access_ReadWriteVisible);
    Buffer_ID buffer = view_get_buffer(app, view, Access_ReadWriteVisible);
    i64 records_history = 0;
    buffer_get_setting(app, buffer, BufferSetting_RecordsHistory, &records_history);
    buffer_set_setting(app, buffer, BufferSetting_RecordsHistory, false);
    auto old_mode = vim_state.mode;
    vim_state.mode = VIM_Insert;
    for(i32 size : sizes){
        u8 *bytes = push_array(scratch, u8, size);
        for(i32 i = 0; i < size; i += 1){ bytes[i] = i%72 == 71 ? '\n' : 'b' + i%19; }
        clipboard_clear(0);
        clipboard_post(0, SCu8(bytes, size));

        const i32 warmups = 8;
        const i32 count = 32;
        u64 elapsed = 0;
        i64 original_size = buffer_get_size(app, buffer);
        for(i32 i = 0; i < warmups + count; i += 1){
            view_set_cursor_and_preferred_x(app, view, seek_pos(0));
            u64 start = clipboard_probe_cpu_ns();
            vim_paste(app, view, buffer, &vim_registers.system);
            u64 duration = clipboard_probe_cpu_ns() - start;
            if(buffer_get_size(app, buffer) != original_size + size){
                fprintf(stderr, "CLIPPASTE incorrect insert size for %d bytes\n", size);
                break;
            }
            if(i >= warmups){ elapsed += duration; }
            buffer_replace_range(app, buffer, Ii64(0, size), string_u8_empty);
        }
        fprintf(stderr, "CLIPPASTE bytes=%d n=%d cpu_ns_per_op=%.3f\n", size, count, double(elapsed)/count);
    }
    vim_state.mode = old_mode;
    buffer_set_setting(app, buffer, BufferSetting_RecordsHistory, records_history);
    fflush(stderr);
}
