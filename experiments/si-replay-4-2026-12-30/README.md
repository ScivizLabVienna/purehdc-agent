# SI pilot 4 — discovering repeated action boundaries

The detector partially recovers hidden spans. There is no replicated overall win against conventional search and equally guided random composition together. In the first 384 worlds at 2 ms it reached 67.285% vs 65.567% for primitive search. In 384 new worlds the figures were 65.415% vs 66.007%. At 1 ms on the repeat the detector beat guided random splicing by 2.727 percentage points but trailed primitive search by 3.960. The splice control was added for the repeat. At 2 ms the eight-slot subset was encouraging against primitives in both runs but the detector did not beat guided random sampling there. Shifted workloads remain problematic. No HDC or JEPA performance claims.

## Reproduce

Linux, single CPU process, GCC 14.2, integer C11, fixed storage, assertions on. Use default 24 seeds per stratum. Do not run competing benchmarks concurrently.

    for src in final repeat report report2 paired; do
      gcc -std=c11 -O3 -Wall -Wextra -Werror "$src.c" -o "$src"
    done
    ./final > new.csv
    ./report < new.csv > new-summary.csv
    ./repeat > new-repeat.csv
    ./report2 < new-repeat.csv > new-repeat-summary.csv
    ./paired < new-repeat.csv > new-paired.csv

The first run is trials.csv and summary.csv. The second is repeat.csv and repeat-summary.csv. Recompute paired.csv from repeat.csv. Timings vary. The two sets of seeds are disjoint. Rows are ordered by stratum for paired.c. Summaries give coverage in thousandths of a percent, setup in microseconds, strict wins by world. For methods without predictions, precision and recall fields are placeholders. paired.csv gives detector minus comparator in thousandths of a percentage point with approximate 95% percentile intervals from 2,000 paired resamples within the 16 strata. Exploratory intervals do not correct for multiple comparisons or CPU timing drift.

## Task

Cross 7/8 slots, full vs first-four reversal, with/without inserted random actions, and small (4–6) vs larger (7–12) motif dictionaries. Primitive actions are left rotate, swap first two, reverse. Each world samples distinct nonprimitive maps from words of 5–12 actions avoiding adjacent self-cancellations. The learner receives 24 traces, each with 3–5 motifs and random leading and trailing fragments of 0–9 actions. In noisy worlds a random action follows each motif with probability 1/3. No lengths, dictionary, internal boundaries, target identities or noise labels are supplied to search. Trace ends are visible. The simulator and primitives are known. Hidden labels are used for evaluation. This tests exact repeated substring extraction, not a complete nonoverlapping parse.

Matched and shifted sets are unique states from 4,096 sampled compositions of 3–5 motifs from the training and disjoint alternate dictionaries respectively. Sets may overlap in state space. Exclude identity, demonstration prefix states and compositions of contiguous whole training motifs. Targets may be attainable by alternative paths. All-state coverage includes every remaining permutation. One shared traversal scores many possible outcomes. This is not a goal-directed solver. Exact span precision and recall pool occurrences of selected words over the supplied traces, including overlaps. Each correct prediction must match both endpoints. These are in-sample discovery scores, not held-out segmentation accuracy.

## Methods

0 primitive breadth-first search. 1 eight cheap random macros, length 2–24. 2 randomly sample 128 trace starts, consider every surviving prefix. 3 exhaustive detector. 4 same as 2 with 512 starts. 5 repeat only, splice 512 pairs of random training fragments with first length up to five and score prefixes crossing the join. All guided methods build the same prefix tree of substrings up to length 24 with at least five occurrences. For count c, most common left and right action counts l and r, score is floor(4 length^3 (c-l)(c-r)/c). The detector examines all retained nodes. Guided random methods use the identical score on their candidates and can propose the same strings. All macro methods use eight distinct nonprimitive maps, random fill as necessary, followed by primitive actions. Method order randomized per world.

CPU clock includes mining, construction, independent primitive verification of macros, search and inverse-map checking of every newly reached edge. Credit only completed 32-transition batches within the deadline. Budgets are nested. Generation, target enumeration, scoring and a redundant full primitive replay audit after search are outside the clock. Earlier exploratory prototypes used full per-path replay inside the clock. Do not compare timing directly with pilot 3. Hardware, clock resolution and scheduling affect results. Seeded inputs alone cannot reproduce exact timing.

The exploratory directory retains development sources and small development runs, not confirmatory evidence. initial/dev, length/dev2, context/dev3, incremental/dev4, sparse/dev5, macro/dev6 and small/dev7. These trials informed parameter choices. Primary tests use fresh seeds.
