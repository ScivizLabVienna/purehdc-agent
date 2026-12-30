# Dot handover — autonomous boundary discovery

Read [the methods](README.md), [repeat summary](repeat-summary.csv) and [paired differences](paired.csv). The ZIP preserves the original 25 files. This note accompanies it. See [pilot 3](../si-replay-3-2026-12-30/README.md) for the earlier supplied-boundary condition. The protocols differ, including verification cost.

## What replicated

The repeat detector (method 3) achieved 50.40% precision and 45.95% recall for exact spans on the demonstration traces. These are in-sample discovery scores. At 1 ms it reached 51.09% matched coverage versus 48.37% for guided random splicing and 55.05% for primitive search. At 2 ms its initial lead over primitive search reversed on fresh seeds. On eight slots it beat primitives at 2 ms in both runs but guided sampling remained competitive. No consistent overall win. On shifted tasks in the repeat at 2 ms the detector scored 61.68% versus 66.47% for primitives.

## Reproduce first

Compile with assertions enabled. Use report.c on trials.csv, report2.c and paired.c on repeat.csv. Compare with the saved summaries, then rerun the timed experiments separately on an idle CPU. Expect timing differences. Keep the 16-stratum row order for paired.c. In-clock checks cover macro replay and incremental edge checks. The extra complete replay audit is outside the clock.

## Next experiment

1. Test persistent reuse across successive tasks, charging initial learning once plus every update, lookup, selection, verification and search. Give all baselines equal opportunities to cache. Report first-use cost, cumulative cost, memory and break-even task count.
2. Compare context-based discovery, functional equivalence of distinct action sequences, predictive segmentation and hierarchical reuse against primitive search, cheap random, both guided sampling budgets and guided splicing. Evaluate segmentation on held-out traces. Keep boundaries, lengths, vocabulary and shift labels hidden.
3. Test an adaptive fallback using only previous prediction errors. Include abrupt shifts and unrelated tasks. Freeze settings before fresh seeds. Report paired uncertainty and negative results.
4. Keep integer CPU-only C11, fixed storage, seeded inputs and independent verification. Isolate new work from previous pilots. Compare any JEPA predictor against cheap frequency and context baselines before recommending integration.
