# Replay pilot 3 — can experience pay its own CPU bill?

Build with assertions enabled on Linux. GCC 14.2, AMD EPYC 9V74, one process, fixed arrays, integer C11. No model dependencies. Run each separately on an idle CPU. Timings and coverage fluctuate. The raw files are measurements, not bit reproducibility targets.

    gcc -O2 -std=c11 report.c -o report
    for v in pilot confirm repeat; do
      gcc -O3 -Wall -Wextra -Werror -std=c11 "$v.c" -o bench
      ./bench 64 > "$v-new.csv"
      ./report < "$v-new.csv" > "$v-new-summary.csv"
    done

Pilot uses results.csv and exploratory-summary.csv, confirm uses confirmation.csv and summary.csv, repeat uses repeat.csv and repeat-summary.csv. Summary percentages are in thousandths of one percentage point (36719 means 36.719%). Setup is mean microseconds. Win columns compare within the same seed, order and budget on matched coverage rounded down to 0.001 percentage points. -1 indicates missing control. Each summary row averages 256 worlds equally. The four families cross seven/eight slots with full/prefix-four reversal, plus rotate and swap. Order 0 expands primitives first, 1 macros first. Budgets are nested checkpoints, not independent samples.

## What changed since pilot 2

Experience can only predict a future workload if the past contains relevant information. Generate 16 distinct nonprimitive slot maps per world from eight-action words avoiding consecutive identical swaps or reversals. Training shows 24 traces of three concatenated motifs from the first eight. Evaluate unique outcomes of all four-motif strings from the same eight (matched) or the other eight (shift). Also evaluate all remaining permutations (all). Exclude identity, all demonstration prefixes and all eight-action window endpoints. Different strings can yield identical states. Shifted and matched sets can overlap. Search never sees targets. These measures are coverage by one shared traversal, not individual goal-directed task completion. This intentionally structured synthetic workload differs from pilot 2.

## Methods

Every macro search has three primitives and eight macros. Filtered random words fill missing candidates. Guided pools have 32 unique maps. Gain counts extra distinct one- and two-action outcomes, greedily recomputed. Frequency counts exact map occurrences in all length-eight windows, including windows across boundaries. Block methods instead know the correct alignment and length. All methods know length. Within each guided pair the scoring function is identical. Candidate generation differs.

- primitive uses only primitives. fast takes random distinct macros without scoring. Repeat optimizes fast by stopping after eight.
- random and learn use gain only, on filtered random or the 32 most frequent observed maps.
- random_freq, learn_freq and sample_freq use gain plus frequency. The last draws 32 random training windows with replacement, deduplicates and fills gaps with filtered random. This is a stronger control than independent random words.
- freq_only and sample_only drop gain for learned and sampled windows.
- random_block and learn_block use gain plus aligned frequency on random and observed candidates. block_only uses aligned frequency alone on observed candidates.
- Pilot omits sample controls. Confirm adds them on new seeds. Repeat uses another seed range and randomizes method execution order, alternating which action order runs first. No adaptation to test scores within a run.

## Accounting and limits

C clock() measures process CPU from setup through search, including demo processing, candidate creation, selection, queue initialization, deduplication and separate primitive replay of each discovered state. Credit only completed batches of 32 transitions timestamped within the limit. Setup overruns earn zero. Input generation, hidden-set enumeration, post hoc scoring and output are outside the budget. The program continues to the largest checkpoint. This is equal time allowance, not equal instruction counts or device-independent speed. No time spent collecting demonstrations is charged. Demonstrations are given. Dynamic timing, cache effects, fixed order of actions and CPU variation matter. Compare both orders and runs. An exact simulator is available. This does not establish JEPA, HDC or general reasoning performance.

## Interpretation

With macros first at 1 ms, learn_freq reached 36.719% and 35.560% matched coverage in confirm and repeat. Sample_freq reached 29.015% and 31.969%. Repeat paired wins were 154/256. At 0.5 ms repeat reversed the comparison. At 1 ms repeat shifted coverage was 28.571% vs 29.515%. The best matched result at 1 ms used block_only (58.586% repeat), which has privileged segmentation and avoids expensive lookahead. Primitive search reached 49.628% matched and 49.484% shifted. Investigate cheap boundary inference and adaptive fallback before integration. No general advantage from replay.
