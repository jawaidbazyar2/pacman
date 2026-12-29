#!/usr/bin/env python3
"""Cumulative leaf-to-root replay. Only sessions at the same stage can overlap."""
import argparse
import concurrent.futures
import os
from pathlib import Path
import subprocess
from generate import ordered, BUILD


def run(name, directory):
    cmd = [BUILD / 'pacman-lower', '--through', name, '--audit', '--batch', directory]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode:
        raise SystemExit(f"{name} in {directory}:\n{proc.stdout}{proc.stderr}"
                         f"failed with status {proc.returncode}")
    actual, calls, frames, cycles = proc.stdout.strip().split('\t')
    if actual != name or int(frames) == 0:
        raise SystemExit(f"wrong stage: {proc.stdout}")
    return int(calls), int(frames), int(cycles)


def main():
    names = list(ordered())
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('dirs', nargs='+', type=Path)
    parser.add_argument('--start', default=names[0])
    parser.add_argument('--end', default=names[-1])
    parser.add_argument('--output', type=Path, default=BUILD/'stages.tsv')
    parser.add_argument('-j', '--jobs', type=int, default=min(8, os.cpu_count() or 1))
    args = parser.parse_args()
    first, last = names.index(args.start), names.index(args.end)
    if first > last:
        parser.error("start follows end")
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool, args.output.open("w") as out:
        def log(s):
            print(s, file=out, flush=True)
            print(s, flush=True)
        log("stage\troutine\tcalls\tframes\tcycles\tmismatches")
        for stage in range(first, last + 1):
            name = names[stage]
            jobs = [pool.submit(run, name, d) for d in args.dirs]
            rows = [j.result() for j in jobs]
            calls, frames, cycles = map(sum, zip(*rows))
            log(f"{stage+1}\t{name}\t{calls}\t{frames}\t{cycles}\t0")


if __name__ == "__main__":
    main()
