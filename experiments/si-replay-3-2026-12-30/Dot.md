# Dot handover — replay pilot 3

Read [README.md](README.md) and [repeat-summary.csv](repeat-summary.csv). The ZIP preserves the original 11 files. This note accompanies it. Compare [pilot 2](../si-replay-2-2026-12-30/README.md) carefully because this experiment changes the workload and charges setup time.

## Evidence to reproduce

Recalculate the three summaries from the raw CSVs with report.c, then rerun the timing experiments on an idle CPU. Expect timing variability. In the repeat at 1 ms with macros first, learn_freq covered 35.560% of matched targets versus 29.644% for random_freq and 31.969% for sample_freq. It beat sample_freq in 154/256 cases. On shifted targets the comparison reversed (28.571% vs 29.515%). At 0.5 ms matched coverage also reversed. Primitive search reached 49.628% matched at 1 ms. The strongest matched method, block_only, reached 58.586% with known boundaries but fell to 37.021% under shift. Every method knows the motif length. These are state coverage results on synthetic permutations. No general reasoning, HDC or JEPA gain has been demonstrated.

## Next experiment

1. Infer boundaries and lengths from raw demonstrations. Test variable lengths, random offsets and noise. Keep true boundaries hidden except in a labeled reference condition.
2. Compare with primitive search, cheap random, equally guided random, sampled training windows, frequency alone and known boundaries. Test both search orders. Include recurring, partially shifted and unrelated workloads with fresh seeds and unseen goals.
3. Test whether a cheap estimate of predictive error can switch to primitive search when experience stops helping. Use only past observations for switching. Compare against always using either method.
4. Charge all learning, selection, switching, search and independent primitive verification to the CPU budget. Report setup costs, paired differences, uncertainty across seeds and timing repeats. Retain negative results.
5. Keep C11, CPU only, fixed storage, integer computations and replayable seeds. Preserve earlier experiments. Evaluate any JEPA predictor separately against simple baselines before recommending integration.
