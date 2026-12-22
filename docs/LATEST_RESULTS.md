# Verified research updates

This is an append-only result index. Each entry distinguishes published inputs, project-generated controls, host/emulated/physical evidence, missing artifacts and measured versus proposed performance. The version ledger is in [CHECKPOINTS.md](CHECKPOINTS.md). Independent reproduction of bounded recursive self-improvement (RSI) has not been demonstrated.

## 2026-12-11 | v152 and v153: compact index loses; witness identity matters

- **v152, exact fixed policy comparison.** On [SNAP's anonymized Facebook graph](https://snap.stanford.edu/data/ego-Facebook.html), five actual C11 policies issued 16,873 trace rows checked independently for grants and complete optimal IDs. The context-fixed baseline produced 1,300 checked requests versus 1,276 for paid retries (1,536 requests, abstract caps). The post-run diagnostic always-tier projection is not a preregistered or time-verified control. No editor improvement.
- **v153, directed bridge task.** On [SNAP email-Eu-core](https://snap.stanford.edu/data/email-Eu-core.html), sparse direct, compact tier, sorted merge and context-fixed policies agreed on 12,288 scoped results. At 3,072 requests, median serial x86 time including text parse and setup was 3.002, 3.323, 2.965 and 3.093 ms respectively. The compact tier variant lost; the difference between the two simple baselines was small. Excludes unzip, compilation, external exact checking and reporting. No deadline or RSI result.
- **Proof and temporal provenance.** In v153, all 37,104 typed-source [ProofWriter](https://allenai.org/data/proofwriter) outcomes and 5,250 weekly [Mauna Loa CO₂](https://www.statsmodels.org/stable/datasets/generated/co2.html) lag joins matched independent checkers, but stale receipts sometimes retained the same cost or state while substituting the source IDs. v153's directed three-hop control also saw 47 unchanged-count stale witness-ID failures on email-Eu-core. Synthetic edits and scopes are separate from publisher-provided labels and observations. A pure-merge cutoff preserved all 37,104 revised mask outcomes under fixed authorization in an interwave run, but local bound construction outweighed the saved remapping. Complete projection stays the default.
- **Bounded grounding and receipts.** [BabyAI](https://minigrid.farama.org/environments/babyai/) configured sequential GoTo: 3,977 independent transition confirmations exposed co-reference lost by forcing a separate next action and ordering lost by a bag of events. 5,366 effective receipt mutations were refused in a separate authored accounting control; this does not authenticate arbitrary logs.
- **Literature transfer.** [HELIOS](https://arxiv.org/html/2612.15743v1), [OrbitA](https://arxiv.org/html/2612.16741v1), [Boundary Profile DP](https://arxiv.org/html/2612.16720v1), and [vCheck](https://arxiv.org/html/2612.15803v1) motivate exact counts, alternative identity, compatibility and inventory controls. A same-window [HarnessWeaver](https://arxiv.org/html/2612.16328v1) inspired matched-cost held-out mechanism checks; coverage found whole-mechanism failures but not all sparse mixed failures. No paper reproduction claimed.

## ESP32-S3: assembly, firmware emulation, and look-ahead

- **Original scalar kernel:** independent bare-metal QEMU checked 1,024 distances plus 32 query winners. Separate Zephyr v4.5 UART profile booted a full emulated SPI flash image and ran the unchanged C/scalar fixture with a correctness-only wrapper through 72 ordered batches. The original timed wrapper stalled; separate minimal sleep control also stalled. These are emulator results, not native USB, board correctness or speed. The v4.2 physical comparison build remains separate. [Zephyr Espressif QEMU guide](https://docs.zephyrproject.org/latest/boards/espressif/common/qemu.html).
- **Optional vector:** 99,330 target-emulated checks per run validated the carry-based population count. A mask-broadcast candidate reduced 64 mask-data bytes to 4, with both function bodies 106 bytes. The earlier biased arithmetic failed because [the pinned Espressif QEMU helper](https://github.com/espressif/qemu/blob/40edccac415693c5130f91c01d84176ae6008566/target/xtensa/translate_tie_esp32s3.c#L1459-L1544) clamps signed byte addition/subtraction at -127, whereas the [TRM](https://documentation.espressif.com/esp32-s3_technical_reference_manual_en.pdf#page=152) specifies -128. Direct vector stores confirm the pinned emulator behavior. Physical semantics, RTOS register preservation and performance remain unverified. Scalar and vector experiments are not conflated.
- **Assembly primitives:** [Runnable bundling and witness checks](../ports/esp32s3/research/README.md) include HELIOS-inspired exact tie-preserving bundling and a [Creating Intelligence](https://creatingintelligence.org/)-inspired proposal with an exact record-ID gate. Pair-only proposals had 5,273 unwritten matches in the tiny exhaustive control, not an error rate for the author's iterative TAM. The guard agreed with the independent oracle on all 35,072 scoped cases. No approximation supplies truth.
- **Look-ahead:** [CA control](../ports/esp32s3/research/ca-depth/README.md) matched the published Rodkin appendix and seeded complete-rule rollouts. All 32 compatible rules give the same four future states in the appendix. This is a true finite symbolic baseline, not a trained HDC stack. Chip timings remain unmeasured.

## Related project: nativehdc

The public sibling experiment is pinned at [nativehdc 6f2d3eb](https://github.com/ScivizLabVienna/nativehdc/tree/6f2d3eb2cff65e58a18b43893875c1228b926a0b), with its [white paper](https://github.com/ScivizLabVienna/nativehdc/blob/6f2d3eb2cff65e58a18b43893875c1228b926a0b/report/nativehdc-whitepaper-2026-11.pdf), [results](https://github.com/ScivizLabVienna/nativehdc/blob/6f2d3eb2cff65e58a18b43893875c1228b926a0b/STATUS.md) and [implementation](https://github.com/ScivizLabVienna/nativehdc/blob/6f2d3eb2cff65e58a18b43893875c1228b926a0b/src/model.py). It is important prior art: a six-layer conventional Transformer with learned Q/K/V and scalar phase-kernel attention; the trained m=1 formulation is commutative. The noncommutative m=3 binding probe is separate, not a trained m>1 model.

Its three-seed champion reports TinyStories perplexity 5.809 ± 0.014 versus 5.511 for tuned vanilla (lower is better). ProofWriter fine-tuning 50.1% versus 49.9% failed the preregistered one-point advantage gate. A [charted graph probe](https://github.com/ScivizLabVienna/nativehdc/blob/6f2d3eb2cff65e58a18b43893875c1228b926a0b/docs/paper2-draft.md) reports toy gains with unique edge tags, restricted candidates and oracle-supplied intermediate nodes; identity/random diagonal maps tie, pointing to addressability rather than learned gluing. This is not an autonomous chaining result, ESP32 experiment, independent replication or held-out CA result. Compare direct addressed lookup with bundling, charge index/storage, and separate oracle-assisted from self-predicted rollouts.

## Reproduction note
The embedded host smoke passed with strict GCC C11. The original host suite's GCC build stops at the existing static-array bound in tests/test_sdr.c on both pre-merge main and this research branch; the sample merge does not modify the legacy verifier or claim that test passed.

## December 12, 2026: v154–v157

Four waves were replayed against independent checkers, then replayed again after archive extraction. These are project replays, not third-party replications. The unchanged acceptance gate for bounded recursive self-improvement (RSI) did not pass. No physical ESP32-S3 timing was taken.

### v154: exact depth and route controls

- On the [published Rodkin CA dataset](https://huggingface.co/datasets/irodkin/1dCA_r2s20T20), exact consensus certified 77,162 of 100,000 held-out rows at horizon eight after ten observed transitions. The other 22,838 admit multiple forecasts; none were lost to the resource limit. The test rows represent 63,315 distinct rule tables, so rows are not independent rules. This is symbolic identifiability, not trained-model accuracy.
- On 9,216 authored route requests per arm, isolated x86 medians were 4.356 ms for direct traversal and 5.044 ms for positional binary HDC ranking with exact verification and fallback. The matched exact route dictionary was 4.401 ms. Each arm ran 24 rotated fresh processes on one logical CPU. Reusing verified prefixes can avoid proposal work, but endpoint-only fallback missed all 9,984 positives in a separate adversarial panel.

### v155: conditional structural acceleration

- Exact rotate-and-OR on one authored cyclic family reached 9.610 ms versus 10.907 ms for direct traversal, 11.9% lower elapsed time on the same host test and static arena. The structural guard certified only 24 of 60 graphs, with 18,432 fallbacks. All 122,880 arm receipts matched an independent oracle; unchecked use produced 257 invalid positive witnesses and missed four paths. This is not a general 2× result.
- On the [SNAP Wiki-Vote graph](https://snap.stanford.edu/data/wiki-Vote.html) with authored scoped edits, directed landmark bounds reduced some arc visits, but index construction erased the advantage. Median direct/union/scoped/reverse-cache batches were 10.969/12.415/13.667/17.420 ms; stale bounds missed eight deliberately added paths. The graph and replay are not a silicon benchmark.

### v156: fault tolerance and a route stop decision

- For the project's stationary binary width-20 radius-two cellular automaton, under known alignment and trusted distinct frame identities, fixed schedules with four, five and seven starts are optimal for one tagged erasure, one arbitrary bad frame, and one bad frame plus one tagged erasure respectively. With a fixed unknown offset in −1/0/+1, eight starts retain all distinctions any arbitrary starts can supply under the mixed fault model; eight-start minimality is unproved. Three stress schedules yielded 1,216,512 exact oracle comparisons. This is an authored acquisition contract, not the passive [Rodkin task](https://huggingface.co/datasets/irodkin/1dCA_r2s20T20). An Xtensa reducer was checked in emulation; trusted frame IDs and global replay, not vote counts alone, are essential.
- Authored ordered move restrictions for the [2×2×2 cube model](https://github.com/hkociemba/Rubiks2x2x2-OptimalSolver) used 34,992 requests per arm; an independent sticker oracle checked 139,968 complete receipts. Permutation-first screening ran at 35.592 ms versus 33.514 ms for exact half-reuse on one pinned x86 logical CPU with rotated process batches. Permutation equality alone missed twist differences. After three waves below the general 2× goal, generic route ranking is parked.

### v157: retention, verification, and edge scope

- On two typed tables from [Unicode 15.1's bidirectional algorithm](https://www.unicode.org/reports/tr9/), a domain-tight split and merged exact representation each answered 28,928 active one-shot queries over held-out exposure orders. The split used 2,551 versus 2,622 live payload bytes and fewer modeled lookup-byte reads; neither observation is elapsed performance. An authored capacity-limited pooled FIFO control evicted the first exposure in all 16 order-direction panels. Separately, six [IANA backward-file editions](https://github.com/eggert/tz/blob/2026d/backward) replayed under authored out-of-order delivery: 35,396,096 exact prefix-key checks, whereas dropping deletion generations resurrected 111,598 absent-key observations. An authored seventh edition restores four earlier payloads; the old receipts remain stale.
- On a capped ambiguous subset of the [Rodkin author split](https://huggingface.co/datasets/irodkin/1dCA_r2s20T20), the project's two simulated one-bit reset probes certified 12,330 cases with an adaptive tree versus 12,314 with an optimized fixed pair out of 14,191. Explicit witnesses show 1,629 cannot be settled with the allowed probes. The adaptive gain required substantially more work. This is not passive forecasting or hardware.
- Three ESP32-S3 QEMU ELF runs passed 28,884 exact whole-vector comparisons each. Direct row-major processing avoided a fresh transpose; already-packed input tied its word traffic. On a [Wiki-Vote](https://snap.stanford.edu/data/wiki-Vote.html) indegree proxy only 48 of 5,288 eligible counts used the 30/31-vote [carry-save](https://arxiv.org/html/2412.16370v1#S3.SS2) specialization. Its modeled instruction reduction was 2.71% for 1,029 additional symbol bytes. Reserve the optional specialization; no hardware speed claim.
- Eight C11 arms matched 165,888 complete receipts on [Cassandra query.s2](https://pomdp.org/examples/) with authored initial priors and revisions. Discarding correlation despite equal marginals changed 14 of 1,296 original next decisions. Reconstructing the full output erased the factorization advantage in the correlated multiply-accumulate proxy. These are exact checks, not observed field trajectories or elapsed time.
- [Creating Intelligence](https://arxiv.org/abs/2606.31819) motivated a finite typed pair-count control. The largest summary class had 48 compatible assignments; a pair-only gate falsely accepted 2,592 cases. A separate exact audit showed that three extra subset summaries are necessary in the worst case and sufficient **if** trusted same-revision subset queries are available. This is a diagnostic on authored records, not replication of the author's full memory method or authority inferred from pair counts.
- For the offline editor, independent checks covered 4,608 deletion masks and 360 winners across [WordNet](https://wordnet.princeton.edu/), [Wine Quality](https://archive.ics.uci.edu/dataset/186/wine+quality) and [ProofWriter](https://aclanthology.org/2021.findings-acl.317/)-derived scopes. In two proof scopes, individually safe deletions lost alternatives when merged. Fixed union with exact fallback beat the staged editor on charged work in all three families. This is a negative RSI control, not inherited improvement.

## December 13, 2026: v158–v161

These are project replays against independent implementations or oracles, not third-party replications. Storage and work counts below are scoped to their stated representations; none of these waves establish elapsed speed, physical ESP32-S3 performance, or bounded recursive self-improvement (RSI).

### v158: recover evidence without adding an observation

- On the [published Rodkin CA dataset](https://huggingface.co/datasets/irodkin/1dCA_r2s20T20), the project omitted frame X5 from X0–X9 and asked for X17. Among 57,909 distinct-rule cases with at most eight free rule bits, exact treatment of the two transitions through the missing frame certified 43,742 forecasts versus 36,737 when those constraints were discarded. With X5 known, 43,820 certified; 5,406 cases were excluded by the free-bit cap. Picking the first consistent completion would be wrong in 8,606 cases. These are consensus and abstention counts, not trained-model accuracy.
- On five pinned [SPDX license-list releases](https://github.com/spdx/license-list-data/releases), independently checked retention preserved all 104,534 safe requests with 384 history bytes (44,283 persistent bytes including dictionaries and controls), versus 104,376 for a record-only baseline. Authored restore phases test why equal endpoints do not establish uninterrupted validity. This is data-version reasoning, not a license determination.
- On the [IANA tzdb backward-file fixture](https://github.com/eggert/tz/blob/2026d/backward) plus authored version faults, a 126-byte Xtensa conditional update passed 63,502 calls in each of three ESP32-S3 QEMU ELF replays; four mutants failed. Modeled split-byte asynchronous reads could produce an apparently valid value that was neither endpoint. No physical target or concurrency measurement.

### v159: compact exceptions and distinguishing explanations

- The pinned [IANA DNS TYPE table](https://www.iana.org/assignments/dns-parameters/dns-parameters.xhtml) contains 112 disjoint rows covering the domain. The singleton-exception encoding uses 68 modeled bytes including its header, versus 158 sequential, 214 restart and 264 endpoint bytes in the tested formats. All 262,144 source-table receipts and 2,228,224 authored boundary receipts matched; ten malformed inputs were refused. Only seven rows span multiple values, so the win is specific to the table shape.
- In the no-default signed monadic subset from [ProofWriter](https://aclanthology.org/2021.findings-acl.317/), three native arms each matched 6,587 full signed receipts. In 205 of 254 multiple-explanation questions, alternatives agreed on the target but differed on other consequences. Shared closure used 50,124 modeled rule visits versus 111,707 standalone packed. This applies only to the scoped, listed alternatives.
- On [Cassandra Concert](https://pomdp.org/examples/concert.POMDP) with authored uncertain ordering, endpoint-posterior equality failed to preserve initial likelihood in 5,124 cases. The full prefix-built leaf cache used 787,320 counted map products plus 384 bytes per cached word; Pareto used 1,944,504 products and 495,351 dominance comparisons. In a separate authored audit, a singular update hid ties unless all live IDs were restored. For the editor, full-slate fixed bit slicing beat the learned cache on charged modeled work; no inherited gain.

### v160: overlaps, dependencies and provenance

- Across [Unicode DerivedCoreProperties 15.1 and 17.0](https://www.unicode.org/Public/17.0.0/ucd/DerivedCoreProperties.txt), four C11 arms and an independent checker matched 8,912,896 complete position receipts. There were 11,924 point/property-set changes and 151,644 unchanged sets with changed physical lines. In 17.0 the merged payload used 75,388 serialized bytes versus 106,870 flat; a dense-page control used more payload than the merged arm but fewer modeled successful lookup bytes. A first-row-only control loses overlapping values.
- Inspired by the distinction between representation recovery and class evidence in [SupHDC](https://arxiv.org/abs/2609.32320v1), a separate authored linked-coordinate score test certified 1,238 of 6,144 labels versus 852 using independent bounds. Reusing stale link evidence falsely certified 123. This is neither a project replication of SupHDC nor a measured speedup.
- On authored 30-step logs from [Cassandra Marking](https://pomdp.org/examples/marking.POMDP), full unnormalized belief equality reduced counted transition contributions from 639,914 to 217,380, adding frontier storage, field-pair tests and fanout work. First-ID-only and normalization-only versions gave 865 and 534 wrong receipts. Separately, a 76-byte Xtensa same-source two-hop kernel passed three QEMU ELF replays of 55,297 attempts each; pooled evidence falsely accepted 7,805 unsupported authored queries. Neither is hardware performance.
- In a project-generated three-symbol erasure test constructed from solved [Norvig top95](https://www.norvig.com/top95.txt) grids, local two-color swaps leave 411 scopes disconnected and wrongly force 45,023 pair relations. Exact permutation orbits are different from local-swap components. These are not original Sudoku solve-speed results.

### v161: an exact certificate can be wrong about the world

- On the full [UCI Optdigits](https://doi.org/10.24432/C50P49) publisher split, 3,823 training rows and 1,797 held-out images, eight authored row erasures per image produced 14,376 requests. Exact common-image margins certify 10,041 stable unique nearest-prototype decisions versus 277 with independent score bounds. Of those stable decisions, 364 disagree with the ground-truth digit. The equally exact row-specialized scalar baseline uses 1,000 model bytes versus 1,280 packed. An 85-byte linked Xtensa pair-margin kernel passed three emulator runs with 52,734 authored attempts each, including 4,419 invalid inputs refused and five mutants rejected. It is not a full classifier or a physical-board benchmark.
- A fixed-point transfer of the order-four delay cell from [LegHD §II-B](https://arxiv.org/html/2612.00269v1) missed 49,835 of 177,408 exact threshold queries on [WDC–SILSO monthly data](https://www.sidc.be/SILSO/datafiles) at a modeled 64-byte cap. The high-precision reference missed 49,860 on the same task and the exact threshold bit ring missed none. No training/readout replication or general verdict about LegHD classification. In a separate authored [VFT](https://arxiv.org/html/2611.24962v1)-inspired test, all 4,096 states were distinct at one scale, yet opposite target classes had overlapping convex hulls: no affine readout can separate them all.
- A frozen 64-program geometry grammar inspired by [Rel-SAR](https://arxiv.org/abs/2501.11896) and [ARC-VSA](https://arxiv.org/abs/2511.08747) fit no full demonstrations for any query in 400 published [ARC-AGI](https://github.com/fchollet/ARC-AGI) evaluation tasks. In a separate authored transfer on those input grids, 992 of 1,024 scopes had a unique output, 588 with multiple explanations. The native and independent checker matched 16,505 revision masks. This rules out the narrow grammar as a standalone solution, not either published method.
- Across two releases implementing [Unicode Script_Extensions](https://www.unicode.org/reports/tr24/#Data_Files), 2,228,224 position receipts per exact layout matched an independent checker. At 147,039 positions the same effective set had changed source-line provenance. Sharing the set dictionary reduced modeled row-plus-set payload from 60,722 to 59,806 bytes without sharing revision identity.
- Across 18 exposed [WordNet](https://wordnet.princeton.edu/), [Wine Quality](https://archive.ics.uci.edu/dataset/186/wine+quality) and [ProofWriter](https://aclanthology.org/2021.findings-acl.317/) editor tasks, exact C11 and independent checks covered 13,824 masks. Optimized singleton diagnostics conflated 26,999 higher-order challenge pairs; pair-aware diagnostics still conflated 3,694 and hid 40 changes. Full fixed greedy tied optimum width on this exposed set. None of these editor checks establish inherited gain under sealed evaluation.

The seven official arXiv announcement listings remained on December 11 during these waves; the cited transfers use existing work, not four new papers or four reproductions.

## December 14, 2026: v162–v166

Five checkpoints passed exact local and fresh-archive replays. Only the x86 experiments below measured elapsed performance; ARM and ESP32-S3 evidence is emulator correctness. Authored variants are distinguished from publisher labels. No new physical timing or independently reproduced recursive self-improvement (RSI).

### v162: exact verification and filter cost

- Across 25,376 ground-pair tests on a restricted [ProofWriter](https://aclanthology.org/2021.findings-acl.317/) fragment, an exact join and a sparse role-XOR OR prefilter gave the same decisions. At the same 2,368-byte arena cap the filter saved 1,955 exact reads but added 3,624 bit reads, 3,952 bit writes and 13,028 hashes. These are counts, not timings.
- On [Optdigits](https://doi.org/10.24432/C50P49), 230,016 comparisons with an independent oracle matched. A retained 360-byte table reduced absolute-difference terms by 7.26% for row masks and 1.79% for mixed masks before lookup costs; eager cold builds added 41,402,880 terms. A separate authored Xtensa runner matched 30,029 cases in each of three QEMU runs. In 9,216 boxes a single possible strict winner did not exclude other possible tied winners.
- Exact checks motivated by [resonator cleanup](https://www.frontiersin.org/journals/artificial-intelligence/articles/10.3389/frai.2026.1793314/full) found 1,812 ambiguous cases among 12,732 locally stable XOR cases. Rank or local stability alone did not establish exact witness uniqueness. This is a scoped mathematical transfer, not a replication.

- In a 64-byte [SILSO](https://www.sidc.be/SILSO/datafiles) lag control, tuning for single queries reduced their abstentions but more than doubled abstentions for AND queries. [Unicode CaseFolding](https://www.unicode.org/Public/17.0.0/ucd/CaseFolding.txt) can retain an output while changing its exact source alias. Optdigits editor hindsight saved only 4.32% of visits before charging discovery; inherited changes produced no same-state effect.

### v163: retained packing and resilient support

- On the tested AMD EPYC 9V74 x86/GCC setup, retained mixed Optdigits packing gave paired median speedups of 1.65× and 1.63× against the fastest scalar arm (two processes, 16 blocks each; same verified outputs). The retained known-row median favored the scalar table. Applicable build, scoring and writes were timed; data preparation and fitting were not.
- In an authored typed 48-node [Wiki-Vote](https://snap.stanford.edu/data/wiki-Vote.html) control, 712 of 992 baseline scopes were positive; only 496 survived every allowed single intermediate loss. Raw path counts overclaimed 142 and greedy packing missed 41. Counts do not establish an HDC speedup.
- An [agent tool-reuse](https://arxiv.org/abs/2612.17463v1) transfer compared charged exact table preparation against fixed and adaptive reuse controls. The best overall change was under 1% in its tested cost model; no reliable RSI gain.

- Authored revision streams on [R datasets](https://stat.ethz.ch/R-manual/R-devel/library/datasets/html/00Index.html) showed a 64-byte store gains on anticipated changes but loses on surprise, and stale reuse gave 766,570 wrong decisions. [VEL](https://arxiv.org/abs/2612.18128v1) and [log-sum-exp memory](https://arxiv.org/abs/2612.18354v1) inspired distinct shift and collective-mass checks; same-task gains and max-only margin shortcuts did not generalize to their authored controls.

### v164: instruction sensitivity and proof alternatives

- With native bit-count features enabled, retained mixed Optdigits packing was 1.62–1.69× as fast as the paired fastest scalar arm. Disabling scalar POPCNT, AVX-512 VPOPCNTDQ and BITALG together changed the ratio to about 0.65×. This is build sensitivity, not isolated instruction causality. A separate AArch64 Cortex-A53 QEMU check matched 28,752 official-split mask receipts; there is no ARM timing inference.
- On 573 positive RelNoneg depth-3 source theories from [ProofWriter](https://aclanthology.org/2021.findings-acl.317/) ([AI2 release](https://aristo-data-public.s3.amazonaws.com/proofwriter/proofwriter-dataset-V2020.12.3.zip)), all 6,678 publisher labels agreed. The offline qualification asks whether an **ordered pair of premise arities** is necessary, not whether a named rule transferred. Of 26,712 base request/pair rows, 1,808 required it and 1,130 had both kinds of proof. Retaining only the first clean producer incorrectly declared 80 mixed rows forced across base and withdrawal tests. The authored withdrawals are not publisher labels. [LENS](https://arxiv.org/abs/2612.17584v1) inspired explicit evidence linkage, not this closure algorithm.
- Four relevant preprint versions were reviewed. [RSI-Compass](https://arxiv.org/abs/2612.18769v1) and [FOLIO translation](https://arxiv.org/abs/2612.18742v1) inspired authored normalization and signed-evidence diagnostics; [RedRSI-RL](https://arxiv.org/abs/2612.18215v1) and [RePract](https://arxiv.org/abs/2612.18043v1) were controls only. None was claimed as a paper replication.

### v165: software bit count and shifted cues

- In the same host test, retained mixed native packing reached 1.65–1.67× versus paired scalar. Without the bit-count features, inline software counting beat the default helper but both lost: about 0.68–0.69× and 0.65–0.66× of scalar speed, respectively. A separate ARMv7 Cortex-A15 QEMU run matched 28,752 mask receipts with NEON enabled and with the fallback forced. Neither establishes silicon speed.
- In an authored typed two-hop split with 2,048 donors and 32,768 held-out scopes, Walsh rankings equaled additive exact counts while costing four times the setup updates in the work ledger. The forced-new top-four condition beat the fixed baseline with aligned cues (3,077/3,280 vs 1,704), but collapsed under shifted cues (82/3,236 vs 1,650). This is not held-out corpus transfer or an HDC-specific improvement. Historical [complex composition](https://arxiv.org/abs/2611.16363v1) also motivated a separate exact control showing that normalization can reverse rankings when norms vary.

- On [Cassandra Line4](https://www.pomdp.org/examples/line4-2goals.POMDP), half of 3,360 masked action histories had a common optimum; for the remaining half the most recent missing action sufficed on the given horizon. Across two pinned packaged [IANA tzdata](https://www.iana.org/time-zones) releases, terminal offsets changed for only four of 436 common names but source-line identity changed for the other 432. A two-kilobyte delta layout retained all first values, charging more local reads. Stable-ID remapping lowered exact editor work but failed the same-state comparison (six wins, 63 ties, 21 losses).

### v166: first checked witness, withdrawals and exact membership

- Four exact C11 search plans agreed with an independent oracle on 369,097 receipts each across request modes, derived from 104,751 authored queries. With one setup-cold query per scope, no-index scan won all 160 timing blocks. In the no-edit batches, exact packing beat all three other plans in 153/160 blocks; the ratio of scan to packed median times by process and family was 1.19–6.48, including index construction and output. The upper end comes from a constructed parity control. This is an x86 batch result, not an HDC advantage or an ESP32 estimate.
- After withdrawing the first supporting fact on each positive, 20,224 of 26,862 answers remained provable. Resuming the exact scan after the invalidated least witness cut revised scan steps from 842,553 to 463,733; this is a work count, not a timing claim about the suffix change. Separately, on the pinned positive [ProofWriter](https://aclanthology.org/2021.findings-acl.317/) theories, 2,331,586 atom/scenario comparisons matched independent closure. Treating two individually safe withdrawals as jointly safe gave 769 false affirmative query receipts.
- A four-role binary diagnostic inspired by [Creating Intelligence](https://arxiv.org/html/2606.31819v1) found 32,768 absent items that matched themselves on the initial similarity pass across 1,048,576 queries. An exact two-byte lookup control resolved all cases. This rules out using that similarity decision as an exact membership certificate for the fixture, not the paper's similarity objective.
- A 235-byte Xtensa kernel matched three ESP32-S3 QEMU runs of 1,901 calls and detected all 14 deliberately altered variants. Allowing a different witness after withdrawal retained 864 conclusions in the authored controls that a fixed-witness shortcut missed. No measured board performance. The offline editor paid 10,257 more logical work units than its fixed comparator despite more paired wins than losses; no RSI promotion.

- On an authored reporting schedule in [Cassandra Paint](https://www.pomdp.org/examples/paint.95.POMDP), a seven-bit summary preserved all 24,576 single paired corrections; two corrections required at least 11 bits. A 1,948-byte exact store fit both pinned [Unicode Script_Extensions](https://www.unicode.org/reports/tr24/#Data_Files) releases on the tested domain versus 3,700 bytes for dense storage, with extra lookup work. The same first answer did not guarantee the same backup or physical provenance.

No additional relevant preprint was verified in v165 or v166 after the v164 watch. All numbers above retain their individual measured, modeled or emulator scope.

## December 14–15, 2026: v167–v178

Each numbered checkpoint below was checked against its archived replay. Results are limited to the specified workload and evidence class; overlaps, repeated builds and emulated boots are not additional independently sampled workloads. No full-loop physical execution, HDC throughput win or verified recursive self-improvement is established by these checkpoints.

### v167

[ProofWriter](https://aclanthology.org/2021.findings-acl.317/): of 5,451 first proofs lost after singleton withdrawal, 472 conclusions remain provable. A searched backup recovers 439 of those; an indexed search recovers all 472. Independently checked on previously exposed theories; first-witness loss is not proof of absence. **Evidence:** Host replay; separate exact witness kernels in Xtensa emulation.

### v168

Historical [weighted Boolean inference](https://arxiv.org/abs/1304.6810v1) motivated a four-source control: treating shared-proof events as independent created 1,032 false threshold crossings. Changing probe priors erased a small modeled advantage; a fixed exact repair formula tied the adaptive version. **Evidence:** Host controls, modeled work and Xtensa emulator correctness.

### v169

On the [ProofWriter](https://aclanthology.org/2021.findings-acl.317/) depth-5 development split, joint source selection improved on the union of separately cheapest witnesses in 517 of 10,665 same-theory pairs. The development split is not a sealed transfer test. **Evidence:** Independent exact host replay; separate authored Xtensa controls.

### v170

On previously exposed [ProofWriter](https://aclanthology.org/2021.findings-acl.317/) theories, focused cuts avoid all 3,197 broad cap fallbacks but use 2,242,243 modeled work units versus 835,186 for shared-front search. Reducing fallbacks alone did not lower total work. **Evidence:** Host work accounting; separate exact Xtensa checks.

### v171

An authored [multi-index Hamming](https://arxiv.org/abs/1307.2982v3) early-exit test saves exact reads for concentrated near neighbors, but the savings largely disappear for random spread once fallback/index work is counted. An equality-bound shortcut misclassified crafted ties; role-XOR did not beat a strong exact four-hop comparator. **Evidence:** Integer host/Xtensa replay and modeled work, no physical timing.

### v172

A bounded control inspired by [Creating Intelligence v2](https://arxiv.org/abs/2606.31819v2) tests convergence as a clique certificate: it admits 44,341 no-clique cases and misses 1,440 true cliques. Exact source-aware verification remains necessary; this is not a replication of the paper's full architecture. **Evidence:** Independent C11 and JS enumeration; separate Xtensa checks.

### v173

A localized reflection-to-rotation/reflection edit transfers from integer block binding to role-permutation/XOR under a supplied alignment: 32,256 checks across 24 known gauges, preserving cases outside the edited relation. No arbitrary cross-architecture translation or automatic alignment. A separate [LogicSkills](https://aclanthology.org/2026.findings-emnlp.98/) finite countermodel pilot uses independent verification. **Evidence:** Authored exact replay and a finite publisher-grounded host pilot.

### v174

A 96-byte, four-row ledger boots on the ESP32-S3 emulator and matches 95 compiled-in fixture decisions across three launches. It checks revision and ambiguity, but does not yet read commands from external serial input. A zero-distance candidate alone can hide ambiguity. **Evidence:** Real emulator boot, embedded fixture; no board.

### v175

Eight SPI-boot ESP32-S3 emulator launches consume 4,481 UART bytes and match all 149 complete replies; five incomplete frames are silent. A separate forced-advice-error check confirms exact fallback, without saving exact work. Per-boot sequence state does not establish durable write identity. **Evidence:** Emulated serial replay and host verification; no board.

### v176

The native USB firmware target builds reproducibly. Zephyr 4.2 retains a 4 KiB system pool; the separate pinned 4.5 configuration reserves no kernel or libc heap. A typed four-row test validates the host harness, not native USB. An isolated [HAPT](https://doi.org/10.24432/C54G7M) replay passes the 18 selected clear holdout windows. **Evidence:** Board-target compile, host mock and separate Xtensa emulator fixtures.

### v177

Raw [HAPT](https://doi.org/10.24432/C54G7M) windows flow over emulated UART into local integer assembly and the ledger: 1,757 expected replies per build, plus 2,461 in independent sealed tests. The new scalar is not yet a condition on an ordered proof. A diagnostic hash collision distinguishes neither live ownership nor provenance. **Evidence:** Two matched emulated builds and sealed replay.

### v178

The emulator now checks a live owner, revision and admitted test scope before returning a unique ordered two-edge witness. Both emulator builds match 3,091 authored/regression replies and 1,726 independent sealed replies. The pinned [QEMU USB block](https://github.com/espressif/qemu/blob/esp-develop-9.2.2-20260417/hw/misc/esp32c3_jtag.c#L18-L34) cannot transfer native USB bytes. **Evidence:** Emulated UART and separate reproducible board-target compiles; not on silicon.

### v178 follow-on controls

- **Sensor model vs. proof:** In the retrospective [HAPT](https://doi.org/10.24432/C54G7M) evaluation with the frozen threshold, 69,355 of 324,091 stride-one windows lie fully within an unambiguous standing/walking annotation under the tested interval interpretations. There are 64,961 correct decisions, 3,225 abstentions and 1,169 standing windows labelled walking. Windows overlap, so the counts are not independent samples. Two interior windows, one per class, have the same exact motion score; neither more precision nor threshold adjustment can separate that pair by score alone. A proof about a stored model observation is not physical ground truth.
- **Decision scope:** The guarded command confirms a conjunction of current evidence and a unique caller-chosen path. The scope declaration is not sensor mounting authentication. A separate typed-policy test matched 13,858 host oracle decisions and rejected 972 altered receipts, but the policy did not enter firmware. A current proof also cannot replace acknowledgement of a newer rejected write.
- **Exact baseline and deployment:** On separate authored schedules based on [SNAP Wiki-Vote](https://snap.stanford.edu/data/wiki-Vote.html), the 648-byte split ledger reduced modeled traffic from 1,333,028 to 1,124,084 bytes in 77,835 mixed-scope commands; this is not a timing result. For the guarded firmware, two relocated native USB board-target builds reproduced the 4.2 and 4.5 image bytes within each profile. No physical USB exchange or board-run result follows. The [reported isolated CA canary](https://github.com/ScivizLabVienna/purehdc-agent/commit/e728a0927b8431f9fbcabd7fbadebb9a363148bd) is separate. Its independent receipt audit matched the canonical results and the deliberate wrap-control rejection; byte-identical copies are not evidence of additional boots.

### v179

A fixed request ID selects the endpoint from a currently admitted class rather than letting the caller choose the endpoint. Both emulator builds matched 4,599 main replies each. A valid path to another endpoint is not a valid decision witness. **Evidence:** SPI/UART emulation and independent checking.

### v180

The firmware runs a compiled local tape without host inputs or network access: 62 events plus EOF, five typed decisions and three same-key live updates. Failed replacement can retain recall without granting fresh decision authority. The [HAPT](https://archive.ics.uci.edu/dataset/341/smartphone+based+recognition+of+human+activities+and+postural+transitions) motion policy does not establish physical truth. **Evidence:** Read-only SPI emulation and reproducible target compilation.

### v181

Staged row publication reduced the mutable ledger from 192 to 120 bytes; direct variable-length tape reduced compiled data from 25,544 to 8,315 bytes. Both preserve the nominal decisions. The memory layout relies on fixed disjoint graph rows; changing that premise can break equivalence. **Evidence:** Host and SPI emulator replay; no cycle or peak-stack measurement.

### v182

A fixed source can change class from 1 to 5 and back without reauthorizing an old observation revision. Five decisions remain on the nominal tape; monotonic revision floors survive withdrawal inside a boot. **Evidence:** Host and SPI emulation; no cross-boot persistence.

### v183

Two enrolled sources have separate revision floors. A second eligible owner can block a fresh decision without undoing an otherwise accepted observation: 14 admissions, nine proofs, five competition refusals on the nominal 64-event tape. **Evidence:** Closed fixture in host/Xtensa replay; not consensus or authentication.

### v184

Explicitly closing a boot-local two-source epoch consumes it. Twenty admissions yield three corroborations. Live agreement alone would wrongly allow six additional decisions in the authored case. The graph depth does not change. **Evidence:** Read-only SPI emulation; enrolled identities and timing are fixed inputs.

### v185

An exact four-edge check adds actual bounded depth to the closed local graph. Among 17 eligible pairs: seven proofs, four ties, three absent routes and three invalid scopes. A [SNAP Wiki-Vote](https://snap.stanford.edu/data/wiki-Vote.html) projection shows a local singleton may hide an outside competitor if graph completeness is not established. **Evidence:** Authored firmware emulation and separate publisher-grounded host control.

### v186

Typed classes select the terminal before exact traversal. Nineteen agreed pairs yield ten proofs, two scope-local ties, four absent routes and three invalid scopes. A failure cache inspired by [Thanks for Failing](https://arxiv.org/abs/2612.21487) did not beat the strongest direct or indexed baseline in any of five tested workloads. **Evidence:** SPI emulation and offline workload controls; no RSI inference.

### v187

On 32 fixed paired [PAMAP2](https://archive.ics.uci.edu/dataset/231/pamap2+physical+activity+monitoring) chest/ankle windows, the integrated fixture issues five correct walking proofs and 27 abstentions. Across the wider held-out set, the deployed motion head yields 254 correct, 50 wrong and 656 silent; alternatives improve coverage but are not promoted. **Evidence:** Publisher data replay; selected fixture is not representative and not live sensing.

### v188

The firmware derives class and decision ID again from both freshly admitted owner records before routing. Nominal decisions are unchanged. Retrospective [PAMAP2](https://archive.ics.uci.edu/dataset/231/pamap2+physical+activity+monitoring) to [MHEALTH](https://archive.ics.uci.edu/dataset/319/mhealth+dataset) transfer improves answers within walk/stand but answers many unsupported activities; no new classifier is adopted. **Evidence:** Integrated emulation, reproduced native builds and offline motion checks.

### v189

Compact reports reduce nominal emulated application output from 25,948 to 6,816 bytes without changing material per-event fields. An independent model checked 17,664 fields across six emulator transcripts, and supplemental input covered all 18 typed routes. **Evidence:** Emulated serial volume and reproducible native compilation, not a latency or silicon result.

### v190

The exact LOCAL189 source-only handoff independently reconstructs all 126 nominal reports; two pinned Zephyr build profiles reproduce. An explicit [MHEALTH](https://archive.ics.uci.edu/dataset/319/mhealth+dataset) test yields eight correct decisions, one wrong standing-to-walking call and seven abstentions among 16 declared trials. A finite [Theta](https://arxiv.org/abs/2612.25075v1)-inspired HDC edit needs source ownership; original exact masks are smaller. **Evidence:** Clean builds, mock capture and emulator/host tests only; no new physical validation or RSI.

### Physical fixture scope (separate from v179–v190)

- The [reported physical three-hop fixture](https://github.com/ScivizLabVienna/purehdc-agent/commit/6794392a23f9e12bc38473e480786db1468fecae) has 11 named passing checks, although its printed summary says 10. Independent host replay matched the stored reports. The three stored captures have identical bytes; they do not establish three independent resets.
- The [separate physical Hamming fixture](https://github.com/ScivizLabVienna/purehdc-agent/commit/2cdb7168b1b314dc6c52cb6b47644bb16fe680bd) reports median 19.534 ms for assembly versus 25.132 ms for the fastest compared C arm for a 256-scan batch (1.29×). This is an isolated kernel batch, not full-agent timing. Neither receipt validates the current motion-to-proof loop or native USB capture of its output.

### v191

A retrospective [PAMAP2](https://archive.ics.uci.edu/dataset/231/pamap2+physical+activity+monitoring) / [MHEALTH](https://archive.ics.uci.edu/dataset/319/mhealth+dataset) audit distinguished 14 scope refusals from seven semantic abstentions with the same status. Of nine issued decisions all were walking, including one wrong standing-to-walking call. Retrying improved some walking coverage but added wrong decisions; no head was promoted. **Evidence:** Retrospective host checks and separate emulated report controls; not live motion or independent rate estimation.

### v192

Per-site notices and lossless signed deltas reduced a test tape from 24,835 to 6,835 bytes; dropping both sites instead hid four admissions despite identical CLOSE verdicts. In a separate [Weight Space Programming](https://github.com/larsw/wsp-with-theta/commit/ceb16c5f7bc9d2324b7a9490480ab78e88c40667)-inspired edit control, direct typed edits matched the parity patch and used fewer bytes. **Evidence:** Host and read-only SPI emulator tests; no deployment or speed measurement.

### v193

In a fixed [GOTOV v2](https://doi.org/10.4121/12716081.v2) replay, joint nearest pairing recovered 112 previous skew rejections on the original grid and preserved 744 existing admissions. The table-free exact route checker was smaller than the packed-table comparator; a two-slot advisory queue lost a second witness on 12 of 2,638 true ties. **Evidence:** Retrospective pairing, host and isolated Xtensa emulator controls; no physical synchronization or timing claim.

### v194

Mixed-width sample packing saved 672/680 image bytes on a motion replay and 3,024 bytes on an authored tape across two pinned Zephyr profiles. Five/ten proofs stayed unchanged respectively; linked DRAM and static frames stayed unchanged. **Evidence:** Reproducible target builds and independent read-only SPI replay; no silicon speed result.

### v195

A source-only alternate mixed fixture saved 12,000 bytes in both native build profiles; 9,216 signed scalar values and 3,024 report fields matched. A separate nine-proof diagnostic covered all 20 reachable citation edges, not all routes or refusals. **Evidence:** Native build and mock-capture checks, not physical boot or USB.

### v196

Two input histories each cover all 18 typed routes with 20 proofs, two absences and two ties. Only positive citation fields changed across the chosen revision-only variant; negative decisions need the input history. The primary timed input contract admitted none of 15 [HAR70+](https://archive.ics.uci.edu/dataset/780/har70) trials. **Evidence:** Independent host and SPI-emulated receipt replay; dataset intake is not a new classifier.

### v197

A one-frame host ingress shim matched 23,552 frames and 22,080 fields. Stored labels alone would incorrectly reapprove 13 of 23 refused decisions. Same-value graph renewals can preserve the verdict and invalidate every original proof witness. **Evidence:** Host entrypoint and finite proof controls; no new native input or authority change.

### v198

An interactive UART0 fixture matched 24,064 signed frame echoes and 960 event reports on 12 QEMU launches. A final held sample distinguishes an uncertain refusal from a proof; no timeout substitutes for complete input. **Evidence:** Read-only SPI emulator and independent host reference; not physical serial or timing.

### v199

The guest yields on an empty receive queue. Explicit cancellation after seven staged frames preserves the first committed record and discards the unfinished second record; a fresh epoch can prove. Fourteen sessions matched 24,462 sample echoes, 986 event rows and 100 proofs. **Evidence:** Exact/advisory QEMU and host; known record count, no auto-close or transport recovery.

### v200

A standalone source kit reproduces closed replay builds on Zephyr 4.2 and 4.5; the older profile retains a platform pool, but the application does not allocate. A [Theta-LFM3](https://github.com/Dahl404/theta-lfm3/tree/7ef6a6fa08dac0a5960b6e25069d9ce9c6850c54)-inspired atomic edit control favored direct typed patches (one versus 32 payload bytes with matching metadata). **Evidence:** Native compilation, host checks, and one fresh interactive emulator replay; the native kit has no interactive receive path.

### v201

Explicit terminal input removes the need to declare record count in advance. Two exact-only emulator runs preserve prior committed records; ending with seven frames staged does not produce a new admission, CLOSE or proof. A [SP-LoRA](https://arxiv.org/abs/2612.26269v1)-inspired toy shows that unchanged observed contexts cannot certify outside retention. **Evidence:** Bounded host and QEMU controls; no native USB or board result.

### v202

A receiver-only fix emits normal completion for an empty session. Exact and advisory runs matched at 0, 1, 127 and 128 records: 512 event rows, 796 frame echoes and four proofs. A separate 28,800-case typed diamond benchmark shows checking branches independently falsely approves 5,760 absent cases. **Evidence:** Nine QEMU sessions including the original empty control, plus independent host checks. No full-loop board result or RSI.

### Independent dataset replay and separate board fixture

- An [independent replay of the v187 PAMAP2 panel](https://github.com/ScivizLabVienna/purehdc-agent/issues/2#issuecomment-7809716884) reproduced all eight wearer-by-class result cells: 254 correct, 50 wrong and 656 abstentions. All errors were standing-to-walking; the selected 32-window panel had no errors because all 16 standing windows abstained. This is a fixed publisher-data evaluation, not a sensor or board result.
- A separate [four-fact scalar C persistence fixture](https://github.com/ScivizLabVienna/purehdc-agent/commit/468eb2b8a73a82a9dd3466bf610d8129eca56f5a) reports a physical save and recovery after resets. All six expected outcomes match the published logs, but the three recovery files are identical. This does not independently confirm three resets, power-loss durability, timing, or board validation of the current full loop.

### v202 research controls

A [published 4-by-4 grid](https://pomdp.org/examples/4x4.95.POMDP) gives a bounded temporal test: the 32-bit exact tracker agreed with independent references on 91,297 feasible prefixes and 63,416 zero branches; approximate marginals with the same state width admitted 2,664 impossible branches and lost 502 feasible prefixes. This is not a human activity result. In an [AFTD](https://arxiv.org/abs/2612.25922v1)-inspired authored policy test, exhaustive selection by number of verified obligations missed the named-goal optimum in 4,104 of 262,144 cases. A separate offline editor tournament lost all three synthetic regimes to baselines allowed to skip unused pilot work. Neither demonstrates RSI.

## December 17–18, 2026 (v203–v214)

### Native USB candidate and physical evidence boundary

- The v204–v206 native USB source profiles reproduce on pinned Zephyr 4.2 and 4.5 configurations. v211 independently rebuilds both from a relocated source-only kit: 133,068 and 133,188 bytes respectively, with unchanged binary and config hashes. Its four generated offline fixtures contain 40 application reports and 896 sample echoes. These are not physical native USB captures. v213 adds a host-only evidence preflight that rejects malformed reset/power data and duplicate aliases; it does not attest physical events or modify firmware. v214 checks the archive against the complete expected file list.
- The [public ESP32-S3 hardware handoff](../ports/esp32s3/HARDWARE_HANDOFF.md) covers the Hamming canary, not the current full-loop native USB firmware candidate. The native USB source/checker kit is not included in the repository. The [Hamming bench logs](https://github.com/ScivizLabVienna/purehdc-agent/commit/2cdb7168b1b314dc6c52cb6b47644bb16fe680bd) report powered resets and differ in initial cycle values; they do not independently establish separate cold-power cycles or repeatability of a native USB agent session. Do not equate UART0 emulation, an in-app restart, a host reconnect, a physical reset, and a cold boot.
- In the source-derived framing model, restarting after a partial fixed frame silently changes staged values in 12,288 of 32,768 authored cases. A terminal command sent while one sample byte is pending is consumed as that byte. This is not a measured USB failure rate or proof of a later commit. A bench run should stop transmissions and preserve the incomplete capture if continuity is uncertain rather than infer an application boundary or retry automatically.

### Authoritative graph decisions and advisory limits

- v203 checks 108 exact/advisory event reports over two independent UART0 emulator images. In the later two-session run, the exact typed proof disappears after withdrawal; a same-terminal rival produces a tie without citations, and its withdrawal restores the current named proof. v210 matches the exact 42-report replay, but v211 source review shows that the advisory scorer only ranks the fixed inner two-hop attestation routes. That parity cannot establish ranking of the editable four-hop graph.
- On 384 ordinary and 96 deliberately dense [WN18RR](https://arxiv.org/abs/1707.01476) queries, v212 HDC top four still misses one dense tie. Exact certification preserves status and saves 98 membership probes against lexicographic priority, but pays 189,568 component products plus bundling/sorting. Full citations require all 1,481 membership probes either way. These are operation counts; neither speed nor generalization is established. An independent 262,144-case authored atomic-edit replay shows what counts miss: whole cached receipts were stale in 9,687 cases despite unchanged verdicts. Joint updates or fresh citation reads matched the complete exact reference.
- v213–v214 compare receipt context as well as payload. Structural UART markers alone admit ten same-index replacements across two application sessions; independently expected content rejects them in that known fixture. Compact predecessor deltas require the independently bound same-session predecessor; three wrong predecessors yield structurally valid but wrong content. No compact format was adopted.

### Current sources and negative controls

- [MultiProjHD](https://arxiv.org/abs/2612.29011v1) motivates explicit alignment before prototype transfer. In a separate finite signed-coordinate test, all accepted transferred edits matched an exact typed control; the experiment does not reproduce arbitrary transfer or outperform the smaller direct patch for a known target binding.
- A [Joint Discrete Diffusion](https://arxiv.org/abs/2612.29437v1)-inspired authored chain check compared local support against exact saturated-count dynamic programming. Local support differs in 4,232 of 36,864 graphs and endpoint sets; the exact control agrees with exhaustive enumeration. [A²-JEPA](https://arxiv.org/abs/2612.28528v1) motivates holding state fixed and varying the edit: 768 of 1,024 renewal/withdrawal pairs have distinct exact outcomes. Neither imports a neural model into firmware.
- The v212 editor pilot appears favorable against a weaker fixed word-match baseline. On v213’s retrospective held-family comparison, a stronger fixed policy selected on the other families costs 2.999 ms versus 6.540 ms for that pilot in the same archived timing ledger. No new timing, full all-in gain, or RSI is established. [Recurva](https://arxiv.org/abs/2612.29132v1) is relevant for protocol separation and sealed feedback, not evidence that Pure-HDC’s gate passed.

### Offline motif recognition canary (December 18)

The [NSSN position paper](https://zenodo.org/records/20134374) motivates online creation of composite symbols. A small authored motif test instead isolates retrieval after identical repeat-based admission into 64 slots. With a fixed 32-byte payload ceiling per slot and thresholds fitted on separate perturbation draws, an exact subsequence scan recovered 384/384 deletion-only queries and issued 0/768 false matches on reordered or unseen negatives. The tested ordered 256-bit HDC sketch recovered 0/384 and issued three false matches. An independent permutation control shows that order-sensitive vectors help distinguish identical event counts, but exact subsequence matching still identifies more uniquely recoverable one-deletion queries. The test assumes pre-segmented data, not a replication of NSSN/STDP or deployment. [Higher-order event motifs](https://arxiv.org/abs/2506.00508v3) and [EventHD](https://pmc.ncbi.nlm.nih.gov/articles/PMC9363880/) motivate testing frequency-preserving controls on timestamped event streams before any port. [ChainCIM](https://arxiv.org/abs/2612.27603v1) supplies simulated hardware precedent, not an ESP32 result.

## December 18–19, 2026 (v215–v226)

### ESP32-S3 build geometry and bench evidence

- The original native compile profiles carried an 8 MiB packaged header and runner even though the partition layout targeted 4 MiB. v222 independently rebuilt both pinned Zephyr 4.2 and 4.5 profiles with explicit 4 MiB flash-node length, including a clean relocation. In each profile that changed only one packaged header byte; it was not a hand edit. v223 also corrected the separate 4.5 [mapped aperture](https://github.com/zephyrproject-rtos/zephyr/blob/41d10b59730406bbab4ca9f1fbbe9e96aafb4966/dts/bindings/mtd/zephyr%2Cmapped-partition.yaml); the ESP image and loadable sections remained identical across three clean builds. The 4.2 and 4.5 partition maps are not identical, and a standalone offset-zero image does not establish safe replacement of an existing partitioned installation.
- The two standalone fixtures in v225–v226 use one explicit terminal each and no UART restart. Unchanged C11 host references reproduce 27 tie/restoration reports and 576 echoes plus 15 cancellation reports and 384 echoes. The 64 staged cancellation echoes do not imply commit or a new proof. Archived UART0 RX is not a physical USB capture. Flat TX/RX matches cannot prove cross-direction order, and timeout or reconnect is not a transaction receipt.
- The [public hardware handoff](../ports/esp32s3/HARDWARE_HANDOFF.md) still covers the historical Hamming canary, not the native USB application. Safe installation, board/image attribution, physical boot, USB exchange, reset/power behavior and hardware timing remain open. No new code, hardware kit or executable image is published here.

### Exact baselines, advisory scoring and research limits

- v219–v221 independently checked the fused advisory scorer against the split arm and exact reference. In the two-session full-application UART0 emulator run, 24 inner comparisons activated. Selected traced application work fell about 1%; this excludes other runtime work and does not measure retired instructions, wall time or hardware speed. The independent graph decision remains authoritative.
- The [Frontiers study](https://doi.org/10.3389/frai.2026.1690492) inspired a finite binary comparison of shared, separate and typed codebooks. Calibration changes their ranking; all three accept some unenrolled cases. Direct exact identity remains authoritative. Later authored missing-field controls preserve distinct absent, unique, tied and unknown outcomes; treating missing as mismatch creates 3,449 unsupported absences and 771 unsafe unique outputs on that test.
- Independent [DAVIS](https://rpg.ifi.uzh.ch/davis_data.html) pose support did not satisfy the predeclared boundary gate on the two held recordings. For [C-MHAD](https://personal.utdallas.edu/~kehtar/C-MHAD.html), three frozen trials have independent video labels, but the released records and [author description](https://doi.org/10.3390/s20102905) do not establish the per-trial shared time origin needed for the proposed replay. No paired recognition or physical sensor result is claimed.
- Namespace lifetime is part of the proof even if local revisions restart: v223 finds 2,916 same-lane/local-revision cases with stale lifetime. v226 deletion-only filtering works only with fresh citations and does not cover insertion; direct intersection remains the favorable exact baseline in that control. A one-byte editor payload can represent 141 operations in one sealed eight-key case, but composition leaves that domain for 16,660 of 19,881 ordered pairs per base. No wire codec, measured benefit or RSI is established.

## December 20–22, 2026 (v227–v261)

### Reproducible target and evidence scope

- Ordered mock and archive attribution checks (v227–v229) distinguish complete application reports from incomplete terminal tails. Equal flattened bytes or reported callback order cannot establish delivery or device identity. v230's bounded Xtensa temporal leaf agrees with independent C11 on 19,683 transitions (69 linked symbol bytes vs 74 and 79 C); v231's separate target application produces 41 matching state/verdict rows. v232–v233 opt-in diagnostic replays preserve ordinary output; excluding staged cancellation samples reduces first-session diagnostic count from 384 to 320. Compiled native USB profiles remain distinct from these UART0 images.
- v235 verifies three archived native compile receipts with the same packaged 133,188-byte image, only two with matching corrected 4 MiB mapping aperture. Similar bytes do not attest safe installation. v242 re-parses the [historical Hamming bench](https://github.com/ScivizLabVienna/purehdc-agent/commit/2cdb7168b1b314dc6c52cb6b47644bb16fe680bd): 256-scan medians 19.534263 ms assembly vs 25.132137 ms C-word (1.286567x), 72/72 comparisons. The board stayed powered across resets; this is isolated historical arithmetic, not a population of boards or end-to-end speed. Historical [three-hop logs](https://github.com/ScivizLabVienna/purehdc-agent/commit/6794392a23f9e12bc38473e480786db1468fecae) are byte-identical across three files, with 11 individual PASS lines versus a hardcoded aggregate 10. v244's [TAM logs](https://github.com/ScivizLabVienna/purehdc-agent/commit/9aed7cc4f3fd58ea862381c24a441679254763bc) are also identical across captures. File count is not independent hardware replication.
- v251 freshly reruns the pinned v238 packed tally fixture on host and ESP32-S3 QEMU, with 133,216 exact cases including 608 refusals; v252 repeats both v231 temporal arms, and v253 repeats both v221 full-app UART0 arms with 42 reports and 960 echoes each. New isolated v256–v259 leaves match the reference on 131,072 states/2,097,152 coordinates. Raw stock emulator boot logs include a SHA-256 comparison mismatch followed by continued boot; retain this limitation, not an integrity claim. No new physical, native USB or on-board timing result.

### Exact representation and public sensor data

- v236's full tally+mask uses 12 nominal bytes instead of 18, retaining exact arithmetic and known membership; v254 conditional rank uses six tally bytes instead of ten, only with correct codebook/cardinality. v255 exact-mask-only column reconstruction remains a stronger storage comparator when the mask is authoritative. v257 packed columns require 24 rather than 32 codebook bytes, but the linked leaf grows from 60 to 90 bytes. v258's four-byte sign result loses magnitudes; v259 retains all magnitudes in 16 rather than 64 output bytes, 61 rather than 60 linked symbol bytes. No measured memory high-water or execution speed. v260 compares 43,200,960 same-cardinality pairs over authored panels: full tally min L1=6, no collisions, ternary signs 132,773 collisions; no general identity guarantee. Locally valid yet wrong coordinates remain possible after single data-bit changes in both stored integer and compressed rank representations. Exact independent membership and separate verification remain authoritative.
- Frozen [SIMUL](https://simpleloc.github.io/SIMUL-dataset/) development protocol (v236) and three size-selected held-out recordings (v237, v238, v261) use unchanged two-pocket thresholds without recalibration. Across 358 homogeneous standing/walking windows, pocket3 354 correct/4 wrong, pocket4 352/6, agreement 350/2/6 abstentions. All 44 homogeneous stairs windows are predicted walking by all rules; agreement issues definite labels on 30/34 mixed windows. This is a fixed host reference, not an HDC advantage, population estimate, or independent physical sensor verification. v261's threshold-only clipped nonnegative sum agrees with a separate full-sum oracle on 357,636 authored checks; the maximum full sum needs 39 unsigned bits versus 17 for the capped comparison. This is not exact magnitude preservation or measured device resource usage.
- The [public smartphone-IMU dataset](https://github.com/AZI350/Smartphone-IMU-Three-Positions-Dataset) timing audit (v241–v247) selected three distinct paired recordings before row acquisition. Observed one-second windows satisfying a 30-ms maximum gap vary 20/22, 23/23, and 2/38. Across six trials only one entire trial satisfies the criterion, versus 45/83 individual windows. Different subjects/positions are confounded. No interpolation, physical synchronization or recognition claim. Correlated bits and multiple comparisons invalidate a naive binomial confidence interpretation; pairwise Hamming distances also do not establish absolute typed identities.

### Source reviews and experimental controls

- [THDC](https://arxiv.org/abs/2602.00116v1), [SupHDC](https://arxiv.org/abs/2609.32320v1), [quantization/noise](https://arxiv.org/abs/2604.12079v1), [bit-expanded inference](https://doi.org/10.1587/nolta.2026NCP0008), [ApproxHDC](https://arxiv.org/abs/2606.26547v1) and [Heim](https://doi.org/10.1145/3622797) inform reduced-dimensional or approximate representations. Reported speed/accuracy are specific to their datasets, software and cost model; e.g., SupHDC reports 2.01x on Pi 5 with 2.26 percentage-point mean accuracy loss, not an ESP result. [PathHD](https://arxiv.org/abs/2512.09369v2) includes a final language-model adjudication and does not demonstrate standalone exact HDC reasoning. [NSSN](https://zenodo.org/records/20134374), [SNN-HDC](https://doi.org/10.1088/2634-4386/ae4f1e) and [HDC4MCAI](https://neurosymbolic.asu.edu/wp-content/uploads/sites/28/2025/03/HDC4MCAI.pdf) motivate separate learning/novelty tests but do not validate open vocabulary or exact identities.
- [Sutor's dissertation](https://doi.org/10.13016/h5oa-kucv) and [Creating Intelligence v2](https://arxiv.org/abs/2606.31819v2) provide representational and associative-memory context. Full packed N=1000 triple tensor needs 62,437,500 bytes in the audited idealized layout, distinct from amortized cost and reported laptop throughput. [Geometric priors](https://proceedings.mlr.press/v282/chung26a.html) uses held-out state/action pairs, not entirely new environments; rolled-out accuracy cannot establish exact reasoning. [HoTT-NeSy](https://arxiv.org/abs/2606.17851v2) motivates v256's exact finite control: a valid symmetry depends on invariant evidence and query, and named queries cannot indiscriminately average full group orbits.
- [Léger](https://arxiv.org/abs/2612.29065v1) motivates v250's finite old/new retention control. Across 24 permutations of four old items with two newest fixed, equal aggregate statistics coexist with 72 previously correct old-item losses out of 96 old queries; fresh items remain 48/48. [Weight-space programming](https://arxiv.org/abs/2612.25872v1), [weight averaging](https://arxiv.org/abs/2612.30467v1), and [cross-model alignment](https://arxiv.org/abs/2612.31683v1) further motivate evaluating behavior rather than representation similarity. None demonstrates HDC-space transfer, improved autonomous editing, or the independent RSI acceptance gate.
- User-supplied [Theta-Next](https://github.com/shenlab-thu/theta-next) was reviewed separately from [original Theta](https://arxiv.org/html/2612.25075v1). The pinned [M-33 verification source](https://github.com/shenlab-thu/theta-next/blob/6b46c1c2bc582e0a16017e8435085da93a883678/verification/verify_theta_next_suite.py#L988-L1001) calculates 9.37 GiB under assumed dimensions; it does not instrument a 70B run. The 816 total counts numerical/operator checks, not 816 independent pretrained-model benchmark runs. M-32 combines selection and refitting against unrefitted truncation; fresh evaluation inputs cannot isolate selection effects. The original paper reports latent steps 5–35x slower per step on H100, so its iteration savings are not established wall-clock gains. Evidence-quality review only, no execution or integration.

- v262 independently checks [FAU paired inertial/pressure data metadata](https://osf.io/sgbw7/): one 542,531,664-byte archive exceeds the predeclared small-data intake bound. The loader exposes a common sample-index grid, not independent barometer freshness. The [published labels](https://doi.org/10.3390/s21196559) pool ramps with level walking and include level approaches/exits in stair trials. No raw-data or pressure classifier claim. A [Turath-Nusantara](https://arxiv.org/abs/2612.34617v1) source audit notes that 180 deterministic items are included in both hybrid aggregate totals; under the reported counts, the remaining task receives 17/60 and 6/60 exact outputs. This does not isolate a language-model or guard effect.
