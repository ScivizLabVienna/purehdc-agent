# Independent recorded-data audit (2026-12-30)

Reviewed `Dot.md`, `README.md`, `test.c`, both CSV files, the summary script and the reported summary. The six archive directory entries match the standalone files' uncompressed sizes and CRC32 values. The archive is not an independent experiment.

## Recalculated recorded results

Each CSV contains 15,360 distinct records (four worlds, 128 seeds, ten method/policy combinations, three budgets). The confirmation CSV yields 120 summary groups. Recomputed means, pooled primitive witness lengths and strict paired win counts agree with the reported summary, including two exact half-cent rounding ties (1569.625 and 1602.625, printed as 1569.62 and 1602.62).

At 1,024 attempted transitions, the 512 world/seed pairs yield:

| Method | Mean unseen states |
|---|---:|
| Filtered-gain | 932.127 |
| Random-first | 803.730 |
| Random-gain | 905.129 |
| Replay-gain | 900.564 |
| Replay-first | 795.408 |
| Random-spread | 778.615 |

Filtered-gain strictly exceeds random-first in 510/512 pairs, a 15.975% mean gain. In the full-reversal seven-slot setting, filtered-gain finds 61,631 hard states pooled over seeds versus 30,209 for random-first (104.015% relative increase). Random-gain beats random-first in 497 pairs; replay-gain beats replay-first in 488. Random-gain beats replay-gain in 272 pairs, loses in 236 and ties in four; mean replay-gain is 4.564 states lower. The exploratory CSV likewise has a higher mean for random-gain than replay-gain at this budget.

## Interpretation and boundaries

These are independently recalculated recorded statistics, not independent execution or reproduction of the C experiment. Repeated state coverage across four related permutation worlds is not independent task success or general reasoning. The filter is authored, not learned; selection uses an exact known simulator, and total offline and online cost was not matched. The primitive replay checker is a separate interpreter within the same source, not a separately reproduced external checker. No learned JEPA, HDC model, autonomous abstraction discovery, hardware or inference-speed result is established. The equally guided random comparison does not support a specific advantage from experience replay. All original files and reported negative results remain unchanged.
