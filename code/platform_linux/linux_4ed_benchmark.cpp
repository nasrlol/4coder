// Opt-in benchmark instrumentation. Build both Linux core binaries with -DFCODER_BENCHMARK.
#include <sys/resource.h>

struct Linux_Frame_Benchmark{
    Frame_Benchmark_Sample *samples;
    Frame_Benchmark_Sample frame;
    struct rusage process_start, main_start;
    u64 frames, warmup, index, prev_swap_end;
    b32 uncapped, scroll, offscreen;
    int perf_control;
    i64 main_migrations;
    GLuint *gpu_queries;
    GLuint *fragment_queries;
    PFNGLQUERYCOUNTERPROC query_counter;
    PFNGLBEGINQUERYPROC begin_query;
    PFNGLENDQUERYPROC end_query;
    PFNGLGETQUERYOBJECTUI64VPROC get_query_result;
};

internal Linux_Frame_Benchmark
linux_benchmark_init(){
    Linux_Frame_Benchmark bench = {};
    bench.perf_control = -1;
    char *frames = getenv("FCODER_BENCH_FRAMES");
    if (frames != 0){
        char *end = 0;
        bench.frames = strtoul(frames, &end, 10);
        if (*end || bench.frames < 2 || bench.frames > 1000000){
            fprintf(stderr, "FCODER_BENCH_FRAMES must be between 2 and 1000000\n");
            exit(2);
        }
        bench.samples = (Frame_Benchmark_Sample*)calloc(bench.frames, sizeof(*bench.samples));
        if (bench.samples == 0){
            perror("benchmark samples");
            exit(2);
        }
        bench.warmup = 120;
        bench.uncapped = getenv("FCODER_BENCH_UNCAPPED") != 0;
        bench.scroll = getenv("FCODER_BENCH_SCROLL") != 0;
        // A window system may discard or substitute the visible front buffer after a swap.
        bench.offscreen = (getenv("FCODER_BENCH_OFFSCREEN") != 0 ||
                           getenv("FCODER_BENCH_CAPTURE") != 0);
        b32 gpu_time = getenv("FCODER_BENCH_GPU") != 0;
        b32 fragments = getenv("FCODER_BENCH_FRAGMENTS") != 0;
        if (gpu_time || fragments){
            PFNGLGENQUERIESPROC gen_queries =
                (PFNGLGENQUERIESPROC)glXGetProcAddressARB((const GLubyte*)"glGenQueries");
            bench.get_query_result =
                (PFNGLGETQUERYOBJECTUI64VPROC)glXGetProcAddressARB((const GLubyte*)"glGetQueryObjectui64v");
            if (!gen_queries || !bench.get_query_result){
                fprintf(stderr, "benchmark GL queries unavailable\n");
                exit(2);
            }
            if (gpu_time){
                bench.query_counter =
                    (PFNGLQUERYCOUNTERPROC)glXGetProcAddressARB((const GLubyte*)"glQueryCounter");
                bench.gpu_queries = (GLuint*)calloc(bench.frames*2, sizeof(*bench.gpu_queries));
                if (!bench.query_counter || !bench.gpu_queries){
                    fprintf(stderr, "benchmark GL timestamp queries unavailable\n");
                    exit(2);
                }
                gen_queries((GLsizei)(bench.frames*2), bench.gpu_queries);
            }
            if (fragments){
                bench.begin_query =
                    (PFNGLBEGINQUERYPROC)glXGetProcAddressARB((const GLubyte*)"glBeginQuery");
                bench.end_query =
                    (PFNGLENDQUERYPROC)glXGetProcAddressARB((const GLubyte*)"glEndQuery");
                bench.fragment_queries = (GLuint*)calloc(bench.frames, sizeof(*bench.fragment_queries));
                const char *extensions = (const char*)glGetString(GL_EXTENSIONS);
                if (!bench.begin_query || !bench.end_query || !bench.fragment_queries ||
                    !extensions || !strstr(extensions, "GL_ARB_pipeline_statistics_query")){
                    fprintf(stderr, "benchmark GL fragment queries unavailable\n");
                    exit(2);
                }
                gen_queries((GLsizei)bench.frames, bench.fragment_queries);
            }
            if (glGetError() != GL_NO_ERROR){
                fprintf(stderr, "benchmark GL query allocation failed\n");
                exit(2);
            }
        }
        char *fifo = getenv("FCODER_BENCH_PERF_FIFO");
        if (fifo != 0){
            bench.perf_control = open(fifo, O_WRONLY | O_NONBLOCK);
            if (bench.perf_control < 0){
                perror("benchmark perf FIFO");
                exit(2);
            }
        }
    }
    return bench;
}

internal void
linux_benchmark_gpu_stamp(Linux_Frame_Benchmark *bench, u64 end){
    if (bench->index >= bench->warmup){
        u64 index = bench->index - bench->warmup;
        if (bench->gpu_queries){
            bench->query_counter(bench->gpu_queries[2*index + end], GL_TIMESTAMP);
        }
        if (bench->fragment_queries){
            if (end){
                bench->end_query(GL_FRAGMENT_SHADER_INVOCATIONS_ARB);
            }
            else{
                bench->begin_query(GL_FRAGMENT_SHADER_INVOCATIONS_ARB, bench->fragment_queries[index]);
            }
        }
    }
}

internal i64
linux_benchmark_main_migrations(){
    FILE *sched = fopen("/proc/thread-self/sched", "r");
    long long migrations = -1;
    if (sched){
        char line[256];
        while (fgets(line, sizeof(line), sched)){
            if (sscanf(line, "se.nr_migrations : %lld", &migrations) == 1){
                break;
            }
        }
        fclose(sched);
    }
    return migrations;
}

internal void
linux_benchmark_perf(int fd, const char *command){
    if (fd >= 0){
        size_t size = strlen(command);
        if (write(fd, command, size) != (ssize_t)size){
            perror("benchmark perf command");
            exit(2);
        }
    }
}

internal void
linux_benchmark_begin(Linux_Frame_Benchmark *bench){
    fprintf(stderr, "benchmark GL: %s (%s), %dx%d\n", glGetString(GL_RENDERER),
            glGetString(GL_VERSION), render_target.width, render_target.height);
    fprintf(stderr, "benchmark coverage: %s\n", linuxvars.gl_software_renderer ? "masked" : "branched");
    getrusage(RUSAGE_SELF, &bench->process_start);
    getrusage(RUSAGE_THREAD, &bench->main_start);
    bench->main_migrations = linux_benchmark_main_migrations();
    linux_benchmark_perf(bench->perf_control, "enable\n");
}

internal void
linux_benchmark_report(Linux_Frame_Benchmark *bench){
    linux_benchmark_perf(bench->perf_control, "disable\n");
    struct rusage process_end = {}, main_end = {};
    getrusage(RUSAGE_SELF, &process_end);
    getrusage(RUSAGE_THREAD, &main_end);
    i64 migrations = linux_benchmark_main_migrations();
    if (migrations >= 0 && bench->main_migrations >= 0){
        fprintf(stderr, "main_migrations=%lld\n", (long long)(migrations - bench->main_migrations));
    }
    struct rusage *starts[] = {&bench->process_start, &bench->main_start};
    struct rusage *ends[] = {&process_end, &main_end};
    const char *names[] = {"process", "main"};
    for (i32 i = 0; i < ArrayCount(names); ++i){
        struct rusage &a = *starts[i], &b = *ends[i];
        long user_us = (b.ru_utime.tv_sec - a.ru_utime.tv_sec)*1000000L + b.ru_utime.tv_usec - a.ru_utime.tv_usec;
        long sys_us = (b.ru_stime.tv_sec - a.ru_stime.tv_sec)*1000000L + b.ru_stime.tv_usec - a.ru_stime.tv_usec;
        fprintf(stderr, "%s user_us=%ld sys_us=%ld voluntary_switches=%ld involuntary_switches=%ld minor_faults=%ld peak_rss_kib=%ld\n",
                names[i], user_us, sys_us, b.ru_nvcsw - a.ru_nvcsw, b.ru_nivcsw - a.ru_nivcsw,
                b.ru_minflt - a.ru_minflt, b.ru_maxrss);
    }
    puts("interval_us,active_us,mutex_wait_us,event_poll_us,input_us,tick_us,render_build_us,arena_reset_us,gl_submit_us,swap_us,draw_calls,upload_calls,vertex_bytes,gpu_pass_ns,fragment_invocations");
    for (u64 i = 0; i < bench->frames; ++i){
        Frame_Benchmark_Sample &s = bench->samples[i];
        GLuint64 gpu_ns = 0;
        GLuint64 fragments = 0;
        if (bench->gpu_queries){
            GLuint64 start = 0, end = 0;
            bench->get_query_result(bench->gpu_queries[2*i], GL_QUERY_RESULT, &start);
            bench->get_query_result(bench->gpu_queries[2*i+1], GL_QUERY_RESULT, &end);
            if (start == 0 || end < start || glGetError() != GL_NO_ERROR){
                fprintf(stderr, "benchmark GL timestamp query failed\n");
                exit(2);
            }
            gpu_ns = end - start;
        }
        if (bench->fragment_queries){
            bench->get_query_result(bench->fragment_queries[i], GL_QUERY_RESULT, &fragments);
            if (glGetError() != GL_NO_ERROR){
                fprintf(stderr, "benchmark GL fragment query failed\n");
                exit(2);
            }
        }
        printf("%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu\n",
               (unsigned long long)s.interval, (unsigned long long)s.active,
               (unsigned long long)s.mutex_wait, (unsigned long long)s.event_poll,
               (unsigned long long)s.input, (unsigned long long)s.tick,
               (unsigned long long)s.render_build, (unsigned long long)s.arena_reset,
               (unsigned long long)s.gl_submit, (unsigned long long)s.swap,
               (unsigned long long)s.draws, (unsigned long long)s.uploads,
               (unsigned long long)s.vertex_bytes, (unsigned long long)gpu_ns,
               (unsigned long long)fragments);
    }
    free(bench->samples);
    free(bench->gpu_queries);
    free(bench->fragment_queries);

    char *capture = getenv("FCODER_BENCH_CAPTURE");
    if (capture != 0){
        i32 width = render_target.width, height = render_target.height;
        size_t size = (size_t)width*height*3;
        u8 *pixels = (u8*)malloc(size);
        FILE *out = fopen(capture, "wb");
        if (!pixels || !out){
            perror("benchmark capture");
            exit(2);
        }
        glReadBuffer(GL_BACK);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels);
        if (glGetError() != GL_NO_ERROR){
            fprintf(stderr, "benchmark GL capture failed\n");
            exit(2);
        }
        fprintf(out, "P6\n%d %d\n255\n", width, height);
        size_t row_size = (size_t)width*3;
        for (i32 y = height - 1; y >= 0; y -= 1){
            if (fwrite(pixels + y*row_size, 1, row_size, out) != row_size){
                perror("benchmark capture");
                exit(2);
            }
        }
        if (fclose(out) != 0){
            perror("benchmark capture");
            exit(2);
        }
        free(pixels);
    }
}
