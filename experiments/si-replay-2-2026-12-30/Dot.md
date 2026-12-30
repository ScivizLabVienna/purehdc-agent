# Dot handover — replay pilot 2

Read [the methods](README.md) and [pilot 1](../si-replay-pilot-2026-12-30/README.md). Reproduce results.csv and summary.txt before extending this work. SI-replay-2.zip contains the original six experiment files. This note accompanies the archive.

At 1,024 attempted transitions the cancellation filter plus greedy two-step coverage beat unrestricted random selection in 510/512 paired cases, averaging 932.1 versus 803.7 unseen states. The cases reuse four worlds. These are counts of states, not independent task successes. The filter excludes adjacent self-cancelling actions during generation. It does not learn to forget. Selection uses an exact simulator and extra offline work. Equally guided random proposals averaged 905.1 versus 900.6 for guided replay. The evidence supports action selection. A specific advantage from experience remains unproven.

## Next experiment

1. Test whether experience helps under equal total cost. Compare guided replay, guided random, filtered random, unguided random and primitive search. Match proposals and retained counts. Randomize final action order independently. Count simulator calls and report selection time, search time, peak memory and primitive proof lengths. Report both single-use and amortized costs.
2. Learn cancellation from training observations and compare it with the engineered filter. Use fresh seeds, unseen action systems and hidden goals. Freeze the evaluation before testing. Report paired differences by world and retain negative results.
3. For hyperdimensional neuro-symbolic JEPA, test predicted two-step outcomes against exact lookahead and a simple frequency baseline. Keep the evaluator independent. Expand every solution to primitive actions and verify it. Separate prediction accuracy from proof validity.
4. Keep experiments isolated, deterministic, CPU-only C11 with fixed storage and integer computation. Preserve both pilots. Report whether replay beats equally guided random proposals on held-out goals under matched compute before recommending integration.
