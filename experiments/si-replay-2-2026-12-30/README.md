# Does a memory need to be different, or lead somewhere different?

A second pilot for Dot, extending experiments/si-replay-pilot-2026-12-30 in ScivizLabVienna/purehdc-agent. Standalone C11, static arrays, integer arithmetic. No model or production code changes.

## Reproduce

    gcc -std=c11 -O3 -Wall -Wextra -Werror test.c -o pilot
    ./pilot > rerun.csv
    cmp rerun.csv results.csv
    LC_ALL=C awk -f summarize.awk rerun.csv | LC_ALL=C sort > rerun.txt
    cmp rerun.txt summary.txt

Keep assertions enabled. Summary columns are reversal type (0 full, 1 first four), slots, budget, method, mean unseen states found, mean hard states found, pooled primitive steps per solution, strict wins over random-first, strict wins over first in the same pool. Each row aggregates 128 seeds. The CSV includes denominators. Hard means minimum primitive depth at least ten, computed separately. A separate primitive interpreter checks every discovered path. Search is exhaustive breadth-first until the transition budget runs out. All targets share one traversal. These are state coverage counts, not independent episodes or targeted plans.

## Design

For each world and seed, exclude identity and the endpoints of 16 sampled four-action demonstrations. Keep rotate, swap and reverse. Propose 64 eight-action words per pool and deduplicate by exact map, excluding identity and primitives. Replay joins two demonstrations with replacement. Random samples unrestricted words. Filtered forbids adjacent identical swaps or reversals because they cancel. It is an engineered prior. Unlike pilot one, no free demonstration macros are included. Each nonprimitive method retained eight macros in every run. Results should be compared inside this pilot.

Shuffle each distinct pool before selection. First takes the first eight. Spread greedily maximizes minimum differing slots from retained maps and identity. Gain greedily maximizes new distinct endpoints through two actions including both composition orders and self-composition, ignoring targets. Selected order is also search order. Gain uses additional offline map evaluations, rebuilding the two-step set per candidate. Candidate and search counts match, total compute does not. No claim about wall time. Test.c uses deterministic pseudorandom draws with modulo reduction. Exploratory seeds 1001–1128 used generation order without shuffling. To reproduce exploratory.csv remove the two shuffle lines following memcpy(pool...) and change seed bounds. Reported confirmation uses seeds 2001–2128. Worlds and endpoints repeat across seeds.

## Decision

At 1024 transitions, filtered-gain beats random-first in 510/512 paired cases. Random-gain beats random-first in 497, replay-gain beats replay-first in 488. Average solved counts across four equally weighted worlds are 932.1, 803.7, 905.1, 900.6 and 795.4 respectively in the order filtered-gain, random-first, random-gain, replay-gain, replay-first. Spread on random averages 778.6. Random-gain narrowly exceeds replay-gain in every world on average. In prefix reversal with eight slots, gain beats filtered-first only 72/128 times at 1024. The primary evidence is for avoiding redundant outcomes. No demonstrated advantage of learned memory over equally ranked random proposals.

Next test learned cancellation rules from observations versus the hand-coded filter, randomize retained order, charge selection time, and evaluate transfer to new task families with nonuniform hidden goals. Exact map equality and lookahead assume a known simulator. This is neither formal HoTT nor a JEPA or HDC evaluation.
