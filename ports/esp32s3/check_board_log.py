#!/usr/bin/env python3
"""Check one Zephyr Hamming canary capture; this never opens a serial port."""
import argparse
from itertools import permutations
import re
from pathlib import Path
from statistics import median

HDC = "HDC_PASS pairs=1024 queries=32 fixture=ffcc7911 arms=3"
BATCH = re.compile(r"BATCH round=(\d+) slot=(\d+) method=(c_word|c_group|assembly) scans=256 cycles=([1-9]\d*) receipt=5ac1ca85")
END = re.compile(r"BENCH_PASS rounds=24 methods=3 timer_hz=([1-9]\d*)")
TAGS = ("HDC_", "BATCH ", "BENCH_")
ROM_RESET = re.compile(r"^rst:0x[0-9a-f]+ +\([^\r\n]+\), *boot:0x[0-9a-f]+\b", re.IGNORECASE)
FAULT = re.compile(r"Guru Meditation|(?:task |interrupt )?watchdog (?:timeout|got triggered|reset)|ZEPHYR FATAL ERROR|kernel panic|panic'ed|Brownout detector was triggered", re.IGNORECASE)
METHODS = ("c_word", "c_group", "assembly")
ORDERS = list(permutations(METHODS))


def parse(text):
    if FAULT.search(text):
        raise ValueError("reset/fatal marker in capture")
    lines = [line.strip() for line in text.splitlines()]
    boot_lines = [i for i,line in enumerate(lines) if line.startswith(("ESP-ROM:", "*** Booting Zephyr")) or ROM_RESET.match(line)]
    entries = [(i,line) for i,line in enumerate(lines) if line.startswith(TAGS)]
    if not entries or entries[0][1] != HDC:
        raise ValueError("missing or wrong HDC_PASS; this checker expects the stock Zephyr image")
    if len(entries) != 74:
        raise ValueError(f"expected exactly 74 protocol lines, got {len(entries)}")
    if any(i > entries[0][0] for i in boot_lines):
        raise ValueError("unexpected additional boot after HDC_PASS")
    by_method = {m: [] for m in METHODS}
    for i, (_, line) in enumerate(entries[1:-1]):
        match = BATCH.fullmatch(line)
        r, s = divmod(i, 3)
        method = ORDERS[r % len(ORDERS)][s]
        if not match or match.group(1,2,3) != (str(r),str(s),method):
            raise ValueError(f"invalid BATCH for round {r}, slot {s}, expected {method}")
        cycles = int(match[4])
        if cycles >= 2**32:
            raise ValueError("batch ticks outside uint32")
        by_method[method].append(cycles)
    done = END.fullmatch(entries[-1][1])
    if not done or not 1 <= int(done[1]) < 2**32:
        raise ValueError("invalid or missing BENCH_PASS/timer_hz")
    return int(done[1]), by_method


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path, help="one complete raw capture per invocation")
    args = parser.parse_args()
    try:
        hz, values = parse(args.log.read_text(encoding="utf-8", errors="replace"))
    except (OSError, ValueError) as err:
        parser.exit(1, f"CAPTURE_FAIL: {err}\n")
    print(f"CAPTURE_PASS rounds=24 timer_hz={hz} source=self-reported")
    for m in METHODS:
        v = sorted(values[m])
        print(f"{m} median_batch_ticks={median(v):g} p95_batch_ticks={v[22]}")
    for m in ["c_word", "c_group"]:
        diffs = [a-b for a,b in zip(values[m], values["assembly"])]
        print(f"{m}_minus_assembly median_paired_batch_ticks={median(diffs):g}")


if __name__ == "__main__":
    main()
