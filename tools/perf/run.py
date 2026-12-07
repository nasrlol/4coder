#!/usr/bin/env python3
"""Run instrumented Linux release builds against the same source file on Xvfb."""

import argparse
from contextlib import contextmanager
import csv
import json
import math
import os
from pathlib import Path
import re
import statistics
import subprocess
import tempfile


def percentile(ordered, fraction):
    index = (len(ordered) - 1) * fraction
    before = math.floor(index)
    return ordered[before] + (ordered[math.ceil(index)] - ordered[before]) * (index - before)


def summarize(csv_path, log_path):
    with csv_path.open() as stream:
        rows = list(csv.DictReader(stream))
    if not rows:
        raise ValueError(f"No frame samples in {csv_path}")
    result = {}
    for column in rows[0]:
        values = sorted(int(row[column]) for row in rows)
        if column in ("gpu_pass_ns", "fragment_invocations") and values[-1] == 0:
            continue
        if column.endswith(("_us", "_ns")):
            divisor = 1000 if column.endswith("_us") else 1000000
            result[column[:-3] + "_ms"] = {
                "mean": statistics.mean(values) / divisor,
                **{f"p{q*100:g}": percentile(values, q) / divisor
                   for q in (0.50, 0.95, 0.99, 0.999)},
                "max": values[-1] / divisor,
            }
        else:
            result[column] = statistics.mean(values)
        if column == "interval_us":
            result["fps"] = {
                "avg": 1e6 / statistics.mean(values),
                "min": 1e6 / values[-1],
                "max": 1e6 / values[0],
                **{f"low_{tail*100:g}%": 1e6 / statistics.mean(
                    values[-math.ceil(len(values) * tail):]) for tail in (0.01, 0.001)},
            }
            result["frames_over_20ms"] = sum(value > 20000 for value in values)
            result["frames_over_33_3ms"] = sum(value > 33333 for value in values)
    log = log_path.read_text()
    result["renderer"] = next(line for line in log.splitlines() if line.startswith("benchmark GL:"))
    migrations = re.search(r"^main_migrations=(\d+)$", log, re.MULTILINE)
    if migrations:
        result["main_cpu_migrations"] = int(migrations[1])
    for who in ("main", "process"):
        line = next(line for line in log.splitlines() if line.startswith(who + " "))
        result[who] = {key: int(value) for key, value in re.findall(r"(\w+)=(\d+)", line)}
        result[who]["cpu_us_per_frame"] = (
            result[who]["user_us"] + result[who]["sys_us"]) / len(rows)
    return result


def run_case(args, env, work, binary, stem):
    csv_path = args.output / f"{stem}.csv"
    log_path = args.output / f"{stem}.log"
    if args.capture:
        env = dict(env, FCODER_BENCH_CAPTURE=str(args.output / f"{stem}.ppm"))
    fifo = work / "perf-control"
    command = [str(binary / "4ed"), args.fixture.name]
    if args.cpu:
        command = ["taskset", "-c", args.cpu, *command]
    if args.stat or args.record or args.memory_record:
        os.mkfifo(fifo)
        env = dict(env, FCODER_BENCH_PERF_FIFO=str(fifo))
        control = ["--delay=-1", "--control", f"fifo:{fifo}"]
        if args.stat:
            command = [args.perf, "stat", *control, "-x", ";", "-e", args.stat,
                       "-o", str(args.output / f"{stem}.stat"), "--", *command]
        else:
            sample = ["-e", args.record, "-F", "997"] if args.record else [
                "-e", args.memory_record, "-d", "-W", "-c", "1000"]
            command = [args.perf, "record", *control, *sample, "--sample-cpu",
                       "-o", str(args.output / f"{stem}.data"),
                       "--", *command]
    try:
        with csv_path.open("w") as data, log_path.open("w") as log:
            subprocess.run(command, cwd=work, env=env, stdout=data, stderr=log, check=True,
                           timeout=40 + args.frames / 30)
    finally:
        if fifo.exists():
            fifo.unlink()
    return summarize(csv_path, log_path)


@contextmanager
def benchmark_display(args, env, work):
    if args.display:
        yield
        return
    env.update(LIBGL_ALWAYS_SOFTWARE="1", LP_NUM_THREADS="1")
    display_read, display_write = os.pipe()
    command = [args.xvfb, "-displayfd", str(display_write), "-screen", "0", "1280x900x24",
               "-nolisten", "tcp"]
    if args.x_cpu:
        command = ["taskset", "-c", args.x_cpu, *command]
    with (args.output / "xvfb.log").open("w") as log:
        server = subprocess.Popen(command, pass_fds=(display_write,), stdout=log, stderr=log)
        os.close(display_write)
        try:
            with os.fdopen(display_read) as display:
                number = display.readline().strip()
            if not number:
                raise RuntimeError(f"Xvfb failed to start, see {args.output / 'xvfb.log'}")
            env["DISPLAY"] = f":{number}"
            env["XAUTHORITY"] = str(work / "no-xauthority")
            yield
        finally:
            server.terminate()
            server.wait(timeout=10)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("builds", nargs="+", type=Path, help="instrumented build directories")
    parser.add_argument("--fixture", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--frames", type=int, default=1200)
    parser.add_argument("--repeat", type=int, default=3)
    parser.add_argument("--scene", choices=["scroll", "stationary"], default="scroll")
    parser.add_argument("--uncapped", action="store_true")
    parser.add_argument("--cpu", help="taskset CPU list for the editor")
    parser.add_argument("--x-cpu", help="taskset CPU list for Xvfb")
    parser.add_argument("--xvfb", default="Xvfb")
    parser.add_argument("--display", action="store_true", help="use the inherited DISPLAY and GL driver")
    parser.add_argument("--gpu-timers", action="store_true", help="record OpenGL pass timestamps")
    parser.add_argument("--fragments", action="store_true", help="count OpenGL fragment shader invocations")
    parser.add_argument("--offscreen", action="store_true", help="wait for the draw without presenting it")
    parser.add_argument("--capture", action="store_true", help="save the final offscreen framebuffer as PPM")
    parser.add_argument("--perf", default="perf")
    events = parser.add_mutually_exclusive_group()
    events.add_argument("--stat", help="perf stat event list")
    events.add_argument("--record", help="perf record sampling event")
    events.add_argument("--memory-record", help="perf record event with address and latency weights")
    args = parser.parse_args()
    args.output = args.output.resolve()
    args.output.mkdir(parents=True, exist_ok=True)
    builds = [path.resolve() for path in args.builds]
    if args.frames < 2 or args.frames > 1000000 or args.repeat < 1:
        parser.error("use 2 to 1000000 frames and at least one repetition")
    if len({path.name for path in builds}) != len(builds):
        parser.error("build directory names must be distinct")

    env = os.environ.copy()
    for variable in tuple(env):
        if variable.startswith("FCODER_BENCH_"):
            del env[variable]
    env["FCODER_BENCH_FRAMES"] = str(args.frames)
    if args.scene == "scroll":
        env["FCODER_BENCH_SCROLL"] = "1"
    if args.uncapped:
        env["FCODER_BENCH_UNCAPPED"] = "1"
    if args.gpu_timers:
        env["FCODER_BENCH_GPU"] = "1"
    if args.fragments:
        env["FCODER_BENCH_FRAGMENTS"] = "1"
    if args.offscreen:
        env["FCODER_BENCH_OFFSCREEN"] = "1"

    with tempfile.TemporaryDirectory(prefix="4coder-perf-") as directory:
        work = Path(directory)
        (work / args.fixture.name).write_bytes(args.fixture.read_bytes())
        with benchmark_display(args, env, work):
            results = {path.name: [] for path in builds}
            for iteration in range(args.repeat):
                order = builds if iteration % 2 == 0 else builds[::-1]
                for binary in order:
                    stem = f"{binary.name}-{iteration + 1}"
                    results[binary.name].append(run_case(args, env, work, binary, stem))
                    (args.output / "summary.json").write_text(json.dumps(results, indent=2) + "\n")
                    print(f"{stem}: {results[binary.name][-1]['active_ms']['mean']:.3f} ms active",
                          flush=True)


if __name__ == "__main__":
    main()
