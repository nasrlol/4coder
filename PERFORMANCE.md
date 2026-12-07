# 4coder performance report

## Linux editor profiling, 2026-12-06

Measurements use the existing working tree as the baseline, including its prior lexer, highlighting, and codepoint-map work. The release comparison uses GCC 16.2.0, `-O2`, and `SHIP_MODE` for the core, with the custom layer built in release mode. The test host is an Intel Core i5-10310U with four cores, eight hardware threads, 32 KiB L1 data and instruction caches and 256 KiB L2 per core, and 6 MiB shared L3. Mesa 26.1.8 ran on Intel UHD Graphics CML GT2 through an isolated KWin/Xwayland session. A separate Xvfb session exercised llvmpipe with one raster worker.

The fixture is a snapshot of `code/4ed_api_implementation.cpp` from before this pass, with SHA-256 `e645a28ad3705ae284efe8db7ea729df59fdbb32a84cfa98af094f82afb92217`. The app opened the fixture in its 800×600 Linux window with the repository config, fonts, themes, and two panels. The runner injects a 100-pixel wheel event every third frame, reverses direction every 120 frames, and fixes the animation time step at 1/60 s. It discards 120 warm-up frames, alternates build order, and writes frame samples after each run. Startup scheduling and asynchronous lexing can shift the visible region by a small amount. Use the submitted vertex bytes and draw counts to check workload agreement.

Three runs of 1,200 measured frames per build make up the primary presented comparison. Tables report the median of the per-run statistics unless labeled otherwise. Average FPS is measured frames divided by elapsed time. The 1% and 0.1% lows use the inverse of the mean of the slowest corresponding fraction of frames. Minimum and maximum FPS are instantaneous. An offscreen run draws the same scene, skips presentation, and waits for completion with `glFinish`. Its frame rate measures isolated work on the test host. OpenGL timestamps bracket the editor's one clear-and-draw pass in separate runs. Tick time includes editor state, animations, and indexing. Input time also includes core event dispatch and pre-dispatch bookkeeping. Arena reset time measures the core render arena reset. Physics has no subsystem in this application.

## Frame pacing and subsystem timings

The optimized editor used **11.2% less active frame time** and **10.7% less process CPU time per frame** at the Intel GLX frame cap. In separate offscreen runs, median mean active time fell from 2.295 to 2.106 ms (−8.2%) and median mean GPU pass time fell from 0.456 to 0.418 ms (−8.4%). Offscreen active time was lower in two of three paired runs. The accelerated pass was faster in all three pairs.

| Presented Intel GLX, pooled over 3,600 frames/build | Baseline | Optimized |
|---|---:|---:|
| Average FPS | 59.38 | 59.38 |
| Minimum / maximum instantaneous FPS | 45.71 / 84.88 | 44.91 / 82.11 |
| 1% / 0.1% low FPS | 48.89 / 47.14 | 49.14 / 46.32 |
| P50 / P95 frame interval | 16.823 / 19.269 ms | 16.820 / 19.222 ms |
| P99 / P99.9 frame interval | 20.034 / 20.754 ms | 19.938 / 21.091 ms |
| Slowest frame interval | 21.876 ms | 22.269 ms |
| Intervals over 20 ms / 33.3 ms | 41 / 0 | 30 / 0 |
| P99 / P99.9 active frame time | 4.378 / 5.701 ms | 3.836 / 4.381 ms |

![Presented intervals and active frame time before and after the optimizations](tools/perf/frame-pacing.png)

The timer and presentation cadence dominate the 16.8 ms interval in the paced hardware run. The active phase shrank, but savings in draw preparation primarily increased headroom at the cap. The pooled rarest intervals were slightly worse even though there were fewer intervals over 20 ms. The two presented samples with the longest intervals both stayed under 22.3 ms. Under llvmpipe the buffer swap waits on CPU raster work. In the first software runs, that wait accounted for roughly 90% of active time and the raster worker made the editor CPU-bound.

| Mean phase at the Intel cap | Baseline | Optimized |
|---|---:|---:|
| Active frame wall time | 1.408 ms | 1.251 ms |
| Core input and pre-dispatch bookkeeping | 0.318 ms | 0.352 ms |
| Platform event processing | 0.034 ms | 0.033 ms |
| Tick and editor state | 0.041 ms | 0.039 ms |
| Render preparation | 0.580 ms | 0.483 ms |
| Render arena reset | 0.077 ms | 0.001 ms |
| OpenGL submission | 0.298 ms | 0.292 ms |
| Buffer swap on the editor thread | 0.045 ms | 0.047 ms |
| Measured frame and working-set mutex waits | 0.005 ms | 0.004 ms |

The phase list includes selected regions. Active time also covers housekeeping between them. The 0.047 ms swap is the CPU API call time at the cap. Offscreen `glFinish` took 1.161 → 1.081 ms per frame in the timed GPU runs, including driver and completion wait. The measured GPU P95 pass moved from 0.900 to 0.751 ms and P99 from 1.988 to 1.730 ms.

| Resource use at the Intel cap | Baseline | Optimized |
|---|---:|---:|
| Main thread CPU time/frame | 1.279 ms | 1.131 ms |
| Total process CPU time/frame | 1.467 ms | 1.310 ms |
| Draw calls/frame | 15.96 | 14.96 |
| Vertex uploads/frame | 24.81 | 21.61 |
| Submitted vertex data/frame | 109,460 B | 98,447 B |
| Process minor faults/frame | 78.5 | 34.2 |
| Peak process RSS | 71,664 KiB | 71,788 KiB |
| Voluntary / involuntary context switches per 1,200 frames | 7,866 / 1 | 7,842 / 1 |
| Main thread CPU migrations per 1,200 frames | 750 | 662 |

Process CPU usage across the paced runs was 9.15% → 8.00% of one logical CPU. The application was allowed on logical CPUs 2 and 3. In the offscreen CPU sampling runs, CPU 3 held 77.8% of baseline and 78.6% of optimized samples. Most samples were on the editor thread, with additional driver worker samples. Mutex waits were a small part of active frames. The data favors reducing main-thread work and driver calls over adding workers to this workload.

The uncapped llvmpipe comparison pooled 3,600 frames per build. Average throughput was 70.25 → 70.59 FPS (+0.5%). P50/P95/P99/P99.9 intervals moved from 14.079/17.647/19.331/20.943 ms to 14.069/17.605/19.370/21.665 ms. There were 18 intervals over 20 ms per build. Main-thread CPU time went from 1.461 to 1.429 ms per frame. Software throughput and median latency were close, while the rarest intervals were slower. Applying branched coverage to llvmpipe had increased the median interval mean from 13.90 to 14.81 ms in an earlier comparison. Selecting masked coverage on Mesa software GLX avoided carrying that larger regression into the final build.

## Changes and rationale

- **Fragment shading.** The previous fragment program sampled the glyph atlas, applied text gamma and evaluated the rounded-rectangle signed distance for every fragment before masking one result. The accelerated path evaluates only the relevant coverage. Mesa software GLX keeps the masked calculation because its measured throughput was higher with that path. Both paths use the original text gamma.
- **Render arena.** The Linux system allocator maps and unmaps arena chunks. Retaining the initial render chunk avoids remapping and refaulting the same pages every frame. Outlier frames can still allocate additional chunks, which are released at the next reset.
- **Layout color storage.** Each text layout owns its color storage until it is freed. The container now keeps one small returned chunk of at most 20 KiB, clears the new color range on allocation, and releases oversized chunks. Live layouts can coexist with independent buffers.
- **OpenGL state.** The VAO format, vertex attribute enables and sampler are initialized with the program. View uniforms are set once per frame. This removes repeated driver calls from the draw-group loop while preserving clip, texture and blend ordering.
- **Delimiter scanning.** After one positional lookup the custom layer scans the contiguous token array with a fixed stride. Whitespace and comments do not need a separate iterator pass. The original boundary and balance rules still apply.
- **Vertex generation.** Glyphs with empty bitmaps emit no geometry. Glyph advances still come from the layout. Visible glyphs and rectangles write contiguous six-vertex quads directly into the render group, eliminating the intermediate stack-array copy.

## CPU counters and hotspots

The following user-space PMU counts come from three 2,400-frame offscreen Intel runs per build after the geometry and scan changes. Each counter group ran at 100% of task time. The later Mesa software-path selection changes shader setup on GLX and preserves the accelerated coverage path.

| Metric | Baseline | Optimized | Change |
|---|---:|---:|---:|
| CPU cycles/frame | 1,354,752 | 1,303,307 | −3.8% |
| Retired instructions/frame | 1,180,084 | 1,131,147 | −4.1% |
| Instructions per cycle | 0.875 | 0.869 | −0.006 |
| Retired branches/frame | 189,805 | 179,963 | −5.2% |
| Branch misses/frame | 5,751 | 5,584 | −2.9% |
| Branch prediction accuracy | 96.97% | 96.89% | −0.08 pp |
| perf task clock/frame | 0.761 ms | 0.653 ms | −14.2% |
| Process minor faults/frame from `getrusage` | 77.3 | 34.3 | −55.6% |

Flat CPU samples identified delimiter scanning (6.24%), string-key table lookup in the core (4.58%), glyph generation (4.20%) and `memmove` (3.67%) as leading baseline symbols. The scan was 4.48% after the changes. Glyph generation, including more of the vertex writes, accounted for 8.56% of the optimized samples. Core table lookups and glyph generation remain candidates for deeper profiling on a workload with larger CPU time.

The baseline nesting loop tested the direction while advancing the iterator and inspected token kinds both for trivia and for delimiters. The new loop steps one token at a time in the chosen direction. Core disassembly and GCC's vectorization reports show packed XMM math and SLP-vectorized vertex stores. The old vertex path copied stack data into the draw group. The new path writes the final interleaved vertices at the reserved location. The 28-byte vertex packing works with all existing vertex attributes. A structure-of-arrays layout would require reinterleaving or changing the renderer input format.

The paired stall pass showed user cycles with no executed µops falling from 850,001 to 716,292 per frame (−15.7%). Cycles stalled with a memory load outstanding fell from 521,740 to 463,402 per frame (−11.2%). The measured shares were 58.3% to 62.6% for total stalls and 35.8% to 40.5% for the outstanding-load event in those runs. The events overlap. Dependent table probes, token traversal and glyph-bound lookups are plausible contributors. Flat samples and aggregate events leave individual dependency chains unresolved.

| Retired load events/frame | Baseline hits / misses | Optimized hits / misses | Miss fraction |
|---|---:|---:|---:|
| L1D | 207,322 / 7,575 | 210,775 / 7,635 | 3.52% → 3.50% |
| L2 | 4,513 / 3,064 | 4,690 / 2,948 | 40.44% → 38.60% |
| L3 | 2,614 / 570 | 2,372 / 425 | 17.91% → 15.19% |

The cache ratios use hits plus misses at the same level. L1I-miss qualifying retirements were 5,403 → 4,732 per frame. Completed data-TLB load walks were 487 → 447 per frame and completed instruction-TLB walks were 906 → 878 per frame. L1/L2 counters ran at 100% and the L3/L1I/TLB group ran at 79–80%, with counts scaled by perf.

The Intel load-latency run captured 376 thresholded samples. Median reported weights were 46 cycles for 71 L3-hit samples and 441 cycles for 13 RAM-hit samples. These describe the selected long-latency loads, with sparse RAM samples. System-wide uncore bandwidth and i915 engine counters were inaccessible at the host's perf permissions. Exact memory bandwidth, false-sharing events, GPU occupancy and GPU DRAM traffic are unresolved. The GL logs provide directly observed upload bytes and shader invocation counts.

## Individual changes

The test ladder adds one change at a time. Each adjacent comparison reports the directly affected metric. Run-to-run variation in total frame time was larger than some individual effects.

| Change | Metric | Before | After | Change |
|---|---|---:|---:|---:|
| Fragment coverage on Intel | Mean GPU pass time | 0.504 ms | 0.368 ms | −27.0% |
| Render arena reuse | Mean arena reset time | 28.1 µs | 0.2 µs | −99% |
| Render arena reuse | Process minor faults/frame | 78.9 | 37.6 | −52.4% |
| Layout color storage | Mean render-build time | 0.407 ms | 0.296 ms | −27.3% |
| Layout color storage | Process minor faults/frame | 37.6 | 34.1 | −9.2% |
| OpenGL state hoisting | Mean GL submit time | 0.136 ms | 0.137 ms | +0.001 ms, within variation |
| Contiguous nest scan | Mean render-build time | 0.360 ms | 0.309 ms | −14.2% |
| Direct quads and empty-glyph rejection | Submitted vertex bytes/frame | 107,000 | 98,418 | −8.0% |
| Direct quads and empty-glyph rejection | Vertex upload calls/frame | 24.35 | 21.60 | −11.3% |

State hoisting eliminates 15 per-group attribute or uniform calls and adds two view-uniform calls per frame. That is about 237 fewer calls at 16 groups. The driver-side timing difference is small. The geometry stage reduced transfer volume while the isolated render-build mean moved from 0.309 to 0.338 ms. The full optimized build still reduced render-build time in the paired end-to-end runs. An additional axis-aligned glyph fast path increased offscreen active time from 1.862 to 2.015 ms (+8.2%) and was discarded.

In the Intel fragment-count run, invocations fell from 735,827 to 717,352 per frame (−2.5%). At 480,000 viewport pixels that is 1.53 → 1.49 shader invocations per pixel, including helper invocations. These counts are from a single 480-frame comparison where the exact visible ranges varied slightly. GL preserves draw order and scissor grouping. The Intel ISA dump showed the same 34-instruction SIMD8 vertex shader. The SIMD8/16 fragment variants changed from 39 to 40 static instructions, with zero spills and fills in both. The reported non-SSA register counts increased from eight to nine for SIMD8 and 11 to 12 for SIMD16. The branch controls execution of the atlas sample and shape instructions.

## Compiler and SIMD evaluation

Compiler variants changed the core and Linux platform binaries while holding the custom layer fixed. The offscreen runs used three iterations per variant.

| Core flags | Median active time | Main CPU time/frame |
|---|---:|---:|
| Portable `-O2` | 2.373 ms | 1.007 ms |
| `-O2` without loop or SLP vectorization | 2.222 ms | 0.976 ms |
| Portable `-O3` | 2.347 ms | 0.975 ms |
| `-O3 -march=skylake` | 2.083 ms | 0.867 ms |
| `-O3 -march=skylake -flto` | 2.212 ms | 0.952 ms |

Portable `-O2` ranged from 1.658 to 2.517 ms in this series. The Skylake target lowered median active time by 12% on this host. Tail behavior and run-to-run variance make it a machine-specific option. The portable default stays at `-O2`. A separate PGO comparison trained the core and platform on 2,400 scrolling frames, then rebuilt with `-fprofile-use` and `-fprofile-correction`. Mean active time moved from 1.821 to 1.713 ms (−5.9%) and main CPU time fell from 0.670 to 0.626 ms per frame (−6.6%). PGO remains an optional build input because only the scrolling workload was represented in training.

GCC auto-vectorized the color span loop at `-O3` and generated SLP stores for quad writes at `-O2`. In a standalone, pinned color-span benchmark, scalar, GCC auto-vectorized and manual SSE2 stores took 5.63 / 3.83 / 3.80 ns for eight colors, 7.85 / 4.63 / 5.39 ns for 16 colors, and 40.88 / 13.25 / 27.50 ns for 128 colors. The scalar, auto and manual versions agreed for 0–1,024 colors at all four tested alignments. The editor uses compiler-generated SIMD. The Skylake build was the AVX2-capable comparison. AVX-512 and ARM NEON were outside the available hardware.

## Validation and limits

- The baseline and final release builds produced byte-identical, nonblank 800×600 framebuffers within each renderer on the same plain-text fixture. It included Unicode, tabs, whitespace and a line over 9,600 characters long. Offscreen capture reads the OpenGL back buffer, avoiding the blank front-buffer readback observed on Xvfb. C++ fixture captures had two alignment states across launches, so the final byte-level check used plain text.
- Both normal editor runs passed edit, save, undo, redo and resize. The undo check allowed the configured fade to finish before saving. An AddressSanitizer run of the core and Linux platform completed with a 75,655-byte C++ fixture containing a single line over 70,000 characters long.
- The old and new delimiter scanners returned identical results for 1,682,640 queries spanning missing delimiters, malformed nesting, trivia, direction and query flags.
- Flat user-space samples were available. DWARF CPU call-stack capture was denied at the host's perf settings. Late-frame causality is limited to the recorded phase timings and their relation to the presentation cadence. Other operating systems, GPU architectures and larger editor workloads were outside this test.

## Reproduce

Run this from the repository root in the project's build environment. The temporary source copy keeps metadata generation and benchmark builds isolated from the working tree.

```bash
perf_work=$(mktemp -d)
mkdir "$perf_work/after"
cp -a build/{config.4coder,fonts,themes} "$perf_work/after/"
cp -a layer "$perf_work/"
OUT="$perf_work/after" CXXFLAGS=-DFCODER_BENCHMARK ./build_core.sh ship
(
    cd "$perf_work/after"
    ../layer/custom/bin/buildsuper_x64-linux.sh ../layer/4coder_byp.cpp release
)
python3 tools/perf/run.py "$perf_work/after" \
    --fixture code/4ed_api_implementation.cpp --output "$perf_work/software" \
    --cpu 2,3 --x-cpu 1 --frames 1200 --repeat 3
```

For a comparison, pass both instrumented build directories with identical assets and the same saved fixture. Select logical CPU IDs appropriate to the test host. An explicitly isolated hardware GLX session can run the same command with `--display` in its inherited environment and without `--x-cpu`. Use `--offscreen --uncapped --gpu-timers` for GPU pass timing, `--fragments` for shader invocations, and `--offscreen --capture --scene stationary` for framebuffer comparisons. Run presentation timing separately from the query passes. The runner saves CSV, JSON, and process logs. It accepts `--stat` for hardware counter groups, `--record cycles:u` for flat CPU sampling, and `--memory-record 'cpu/mem-loads,ldlat=30/Pu'` for Intel load-latency samples where supported.

## Linux clipboard profiling, 2026-12-06

The Linux clipboard getter handed the same bytes to the editor on each refresh. Vim requested them twice per paste, and the layer copied each read into its 64-entry history. The getter now delivers each external update once. The layer filters consecutive identical imports and refreshes the Vim system register only when the clipboard history changes. The history cycler can now replace the previous paste with an older clip.

The second bottleneck was cursor placement. In a separate phase-timing run after the clipboard fixes, the 1 MiB insertion spent **69.36 ms** moving the cursor and scrolling, **1.62 ms** replacing text, and **0.012 ms** refreshing the register. Cursor movement requested layouts for every line between the viewport and the destination. A paste spanning more than two viewport heights now starts the scroll near the destination. Both the Vim Insert-mode path and the regular clipboard commands use this placement rule.

| Median editor-thread CPU time per operation | Before | After | Saved | Reduction |
|---|---:|---:|---:|---:|
| Refresh unchanged 64 B clip | 33.9 ns | 22.6 ns | 11.3 ns | 33.3% |
| Refresh unchanged 64 KiB clip | 30.53 µs | 22.5 ns | 30.51 µs | 99.93% |
| Refresh unchanged 1 MiB clip | 458.87 µs | 22.1 ns | 458.85 µs | 99.995% |
| Vim Insert-mode paste, 64 B | 63.52 µs | 32.00 µs | 31.52 µs | 49.6% |
| Vim Insert-mode paste, 64 KiB | 4.030 ms | 0.217 ms | 3.812 ms | 94.6% |
| Vim Insert-mode paste, 1 MiB | 71.09 ms | 1.51 ms | 69.58 ms | 97.9% |

Repeated refreshes produced zero history writes after the fix. In the 1 MiB refresh workload, median peak RSS fell from 171.9 to 107.6 MiB, a reduction of 64.3 MiB. The baseline recorded a write for every refresh, filling all 64 slots with the same clip.

Both builds used GCC 16.2.0 at `-O2`, a ship core, a release custom layer, Xvfb with llvmpipe, and the same Intel Core i5-10310U logical CPU. Seven paired launches alternated build order. Each refresh workload ran 96 warm-ups followed by 200,000, 4,096, or 384 operations, depending on payload size. Each paste workload used eight warm-ups and 32 timed inserts, with 72-byte lines in a plain-text fixture. The probe resets the insertion with undo recording disabled outside the timed interval. The 1 MiB paste comparison uses six complete pairs because one baseline launch exceeded the runner timeout. The viewport effect depends on line count. Desktop transfer, rendering, and display latency are outside the timed regions. Local permissions denied hardware cycle sampling on the editor, so the clipboard results use editor-thread CPU clocks and process peak RSS.

The release regression checks used synthetic text and a second client on a private X11 display. They compared saved bytes for local yank and paste, desktop yank and cut, rectangular copy and paste, Unicode, trailing blank lines, and roughly 1 MiB direct and incremental imports. An extra keystroke after the large inserts checked the cursor position. The checks also exercised empty-register paste, history cycling, history clearing, and paste undo and redo. Incremental X11 receive assembles the chunks before publishing the clip. [X11 incremental selection transfer](https://www.x.org/releases/current/doc/xorg-docs/icccm/icccm.pdf#page=27)

External transfers are asynchronous. A paste issued during an in-flight transfer can still use the previous history entry.

To reproduce the timing, build the two source snapshots in separate directories with the same fonts, configuration, and themes. In each temporary custom source tree, include [clipboard_probe.cpp](tools/perf/clipboard_probe.cpp) immediately before `4coder_byp_bindings.cpp` in `4coder_byp.cpp`. Replace the global F8 binding of `project_fkey_command` with `clipboard_probe` and rebuild the custom layer in release mode. Open a disposable plain-text file on a private Xvfb display, focus the editor, and send F8 with `xdotool`. The probe prints the `CLIPBENCH` and `CLIPPASTE` rows to stderr.

## Large-file navigation and editing, 2026-12-06

The fixture has 100,000 numbered ASCII lines of 79 bytes each, for 7,900,000 bytes. Jumping to its end previously laid out the lines between the viewport and the destination. That also grew the layout cache, which the first edit freed in full. Cursor jumps estimated to span more than two viewport heights now start the camera near the destination. A single edit within one line now defers the shared byte-offset adjustment for later lines. Consecutive changes near the cursor reuse that adjustment. Edits that splice lines and batches materialize the offsets and use the existing line-splice path.

| Median per-run result | Before | After | Saved | Reduction |
|---|---:|---:|---:|---:|
| Cold jump to EOF, editor-thread CPU time | 836.402 ms | 0.054 ms | 836.348 ms | >99.99% |
| First insertion after the jump, editor-thread CPU time | 36.816 ms | 0.737 ms | 36.079 ms | 98.0% |
| Repeated insertion at line 1 | 307.15 µs | 53.90 µs | 253.25 µs | 82.5% |
| Repeated insertion at line 50,000 | 258.82 µs | 51.44 µs | 207.38 µs | 80.1% |
| Repeated insertion at EOF | 172.70 µs | 47.61 µs | 125.09 µs | 72.4% |
| Peak process RSS during the jump probe | 455.6 MiB | 117.2 MiB | 338.4 MiB | 74.3% |

Five paired GCC 16.2.0 `-O2` ship-core and release-layer launches alternated build order on the Intel Core i5-10310U. Each launch measured three cold jumps, then 500 same-position writes per location after 20 warm-ups, with the editor pinned to logical CPU 3. Timing stops before visible layout creation and resetting the insertion. At line 1, the separate visible-layout sample was 37.27 µs before and 37.19 µs after.

Wheel scrolling now applies the target on the next rendered frame with `scroll_duration_ms = 0`. The baseline used a 40 ms easing period. Positive durations still use the cubic scroll rule. The Linux backend accumulates wheel movement when multiple detents arrive in one application step.

The offscreen wheel workload used three paired runs of 480 measured frames after 120 warm-ups on Xvfb and llvmpipe. Median mean active frame time went from 13.578 to 12.696 ms (−6.5%), and mean render preparation went from 0.286 to 0.230 ms (−19.7%). Software raster completion dominated active frame time. Changing the easing changes which lines each frame visits. These runs measure frame work under a repeatable wheel input stream. Physical input-to-display latency and code-indexing costs on large source files were outside this measurement.

On the private X11 display, a five-detent burst advanced the viewport by 100 pixels in the baseline and 500 pixels in the optimized build. Both builds passed 16,000 mixed edit cases verified against a separate byte buffer, including line and column lookups for every position and undo and redo. The production release passed an additional Vim jump, insert, save, undo and desktop yank check on the large fixture.

To reproduce the command timings, include [bigfile_probe.cpp](tools/perf/bigfile_probe.cpp) immediately before `4coder_byp_bindings.cpp` in each temporary layer and bind `bigfile_probe` to F8 in the global mapping. Open a disposable copy of the numbered fixture on Xvfb, focus the editor and send F8. The probe prints `BIGFILE` and `EDIT` rows to stderr. For the scroll comparison, use [run.py](tools/perf/run.py) with the same fixture and assets, instrumented ship cores, and `--uncapped --offscreen --frames 480 --repeat 3`.

## Footer text and scrolling, 2026-12-06

The expanded footer previously passed line zero and a document-sized pixel offset to the text layout on every redraw. The core walked the preceding lines and prepared text colors and glyphs across the resulting range. The offset also assumed one display row per logical line. The footer now anchors the layout at its first visible logical line, with a local pixel offset for partially visible wrapped lines. Tail-following measures backward from the final line using the buffer's face, layout width, and content height.

| Footer CPU preparation per redraw | Before | After | Saved | Reduction |
|---|---:|---:|---:|---:|
| Long compilation log, single-row lines | 26.803 ms | 0.070 ms | 26.733 ms | 99.7% |
| Same log with word wrapping | 12.423 ms | 0.055 ms | 12.368 ms | 99.6% |

The fixture contained 6,001 numbered lines and 609,312 bytes, with a long diagnostic every fourth line. Both layers used GCC 16.2.0 release builds, the same core, an 800 × 600 window on a private Xvfb display with llvmpipe, and editor CPU affinity set to logical CPU 3. Each measurement used three paired launches in alternating order. The table gives the median of the per-launch medians over frames 21–79. The timer used the editor thread CPU clock from footer drawing through text submission, before layout cleanup. GPU execution and display latency were outside the timed interval.

The single-row runs reached the end of the same log in both versions. With wrapping explicitly enabled, the old tail command stopped around byte 304,812. The updated footer reached byte 609,312 and displayed the full final row above the border. The wrapped timings compare the same command and input, with different visible text because the destination changed.

The release input tests exercised a wheel event from idle, a reversal during animation, keyboard paging, tail-following after an append, a window resize, and collapse. Every sampled text origin landed on a whole pixel. A separate capture from the installed release matched the 30 × 15 pixel block containing `pub` in the footer and editor byte for byte. Paging or wheeling away and back restored the footer image, and typing afterward still edited the source buffer.

## Source diagnostic underlines, 2026-12-06

Previously every visible jump marker submitted its own underline and inline label. Several diagnostics on one source line painted the same pixels repeatedly. The renderer now groups visible sticky markers by their current source line. The first error in compiler order takes priority over warnings and notes. A single label includes the additional diagnostic count. Scope and preprocessor annotations consult the same line table. Each underline emits one rectangle per two-pixel step and stops at the viewport edge.

| Release workload | Diagnostic CPU before | Diagnostic CPU after | Saved per redraw | Reduction | Underline rectangles before → after |
|---|---:|---:|---:|---:|---:|
| One diagnostic | 48.715 µs | 35.499 µs | 13.216 µs | 27.1% | 520 → 255 |
| 120 diagnostics on 10 visible lines | 5.700 ms | 0.857 ms | 4.842 ms | 85.0% | 61,200 → 2,550 |

Both variants used GCC 16.2.0 with `-O2`, the same core, an 800 × 600 private Xvfb display with llvmpipe, and editor affinity pinned to logical CPU 3. Each workload used three launches per variant in alternating pairs. Results are the median of the per-launch medians over redraws 21–85. The editor thread CPU clock covered reading markers, parsing messages, and submitting underline rectangles and text. It excluded GPU completion, other rendering, and display latency. The rectangle counts refer to submitted primitives, which the backend can batch into fewer GL draw calls.

The fixture had a leading comment, ten declarations of the form `int call_00 = missing_value + second_missing_value;`, and a trailing comment. The dense test used LF and emitted twelve column-one GCC-style messages per declaration, cycling through note, warning, error, and error. The single test used CRLF and emitted one error on the first declaration. The old renderer included the CR newline cell in its underline on that workload. The dense test submitted 120 inline labels before and ten afterward.

An independent capture from the uninstrumented release compared four diagnostics (a note, a warning, and two errors) with a single preformatted expected label. All source-pane pixels matched, including the first error's message and the `(+3 more)` suffix. Comparison with a clean control verified one-cell underlines for empty and whitespace-only CRLF lines and the final empty line, an underline through a final UTF-8 glyph, and separate underlines on all three display rows of a wrapped line.
