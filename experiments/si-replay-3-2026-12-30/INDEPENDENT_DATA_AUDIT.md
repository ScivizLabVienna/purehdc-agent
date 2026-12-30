# Independent recorded-data audit (2026-12-30)

Reviewed `Dot.md`, `README.md`, all four C files, three raw CSVs and three published summary CSVs. The eleven archive-directory entries match the standalone files' uncompressed sizes and CRC32 values; `Dot.md` accompanies the archive separately.

## Recalculation

Independently aggregated the existing CSVs without executing the experiment programs. All 204 summary groups and all their reported fields agree exactly under the report's stated integer truncation and strict paired win-count conventions. The exploratory, confirmation and repeat files contain 15,360, 18,432 and 18,432 distinct records respectively (52,224 total). This verifies the numerical summaries, not the underlying timing measurements on another CPU.

Repeat, macros first, 1,000 microseconds:

| Method | Matched coverage | Shifted coverage | All-state coverage | Mean setup (µs) |
|---|---:|---:|---:|---:|
| Primitive | 49.628% | 49.484% | 45.980% | 16 |
| Random-frequency | 29.644% | 29.456% | 28.060% | 417 |
| Sample-frequency | 31.969% | 29.515% | 28.126% | 408 |
| Learn-frequency | 35.560% | 28.571% | 27.159% | 433 |
| Frequency-only | 41.022% | 33.902% | 32.182% | 125 |
| Block-only | 58.586% | 37.021% | 35.559% | 58 |

Learn-frequency exceeds random-frequency by 19.957% relative and sample-frequency by 11.233% relative, winning 154/256 paired comparisons against the latter. It trails primitive search at this budget. Known-boundary block-only exceeds primitive matched coverage by 18.050% relative, but trails it under distribution shift by 25.186% relative. Learn-frequency also trails sample-frequency under shift by 3.198% relative. At 500 microseconds, macros-first coverage for learn-frequency (11.706%) trails sample-frequency (12.624%). Frequency-only exceeds learn-frequency matched coverage in the specified 1 ms repeat cell; it still trails primitive.

## Scope

These are source-reported process CPU measurements under equal time allowances, not independently rerun timings, equal basic-operation counts, or endpoint latency measurements. The time accounting includes setup, search and in-program primitive witness replay; supplied demonstration collection, world construction, target enumeration and final scoring/output are outside the budget. Every macro method knows motif length; block-only also receives true alignment. The constructed matched and shifted target sets can overlap. Coverage counts share a traversal, with nested budgets and only four related action-system families, and are not independent goal successes. The experiment contains no HDC or JEPA prediction, learned boundary discovery or independently reproduced proof verifier. No general reasoning or autonomous abstraction advantage follows. Original artifacts and negative results remain unchanged.
