# Pure-HDC research history

Last reviewed: 2026-12-11. See [primary sources and how each was used](SOURCES.md). The public release and numbered research checkpoints use **different version series**. This narrative is a summary. For each recovered version see the [checkpoint index](CHECKPOINTS.md), and for later verified results see [verified updates](LATEST_RESULTS.md). Missing material is explicitly labeled. A recorded result does not mean its replay is currently published in this repository.

## Before the E18 release: what did not work

The public [lineage and round log](../findings.md) traces the design to E4, E6 and E17. E4 supported exact depth on its controlled substrate yet falsified several tabular hypervector browser variants; E6's XOR-bundled dense-text memory performed near random against BM25. In the 2026-11-21 E17 LoCoMo-style episodic retrieval run, cue-bag TAM reached **5.03% R@10**, versus **54.28%** for BM25 (1,531 pairs). The single distinct-cue control recovered 79/80, pointing to evidence aggregation rather than isolated index recall as the problem in that setup. The sibling [nativehdc benchmark](https://github.com/ScivizLabVienna/nativehdc) tested small language-model attention variants; its trained phase arm used commutative m=1, and its reported nulls are not generative capabilities of this agent. See the [pinned comparison](LATEST_RESULTS.md#related-project-nativehdc).

## Origin: the E18 demonstrator and v1.0.1

The original question was whether a small CPU-only C11 agent could encode, retrieve, compose, plan, abstain and persist without a learned tokenizer, neural network or GPU. The public implementation couples binary hypervector operations and byte n-gram encoding to a flat associative store and bounded deterministic control. The original host research also includes a floating-point complex GHRR comparator; it is **not** the integer-only embedded runtime.

Start with [the README](../README.md), [E18 report](../RESULTS.md), [limitations](../LIMITATIONS.md) and [raw results](../results/). The README identifies the public v1.0.1 package as [10.5281/zenodo.24477493](https://doi.org/10.5281/zenodo.24477493), with [10.5281/zenodo.24462795](https://doi.org/10.5281/zenodo.24462795) as its concept DOI. This index uses the GitHub mirror as the public evidence for E18 and does not attest to the contents of the deposited archives. E18 is a technical report, not peer-reviewed.

- Fixed-seed, unique-key relational chains reached the task ceiling through ten hops. The benchmark establishes non-degradation on that grammar, not open-ended reasoning. The 40,000-row store remains a flat scan; the noisy-query result is not a scaling proof or a comparison to a strong semantic retrieval system.
- Gridworld matched exact BFS when the necessary transitions had been observed. Removing part of the observed table produced detours in the tested generator, not evidence of physical navigation.
- Similarity margin missed corrupted stored-row substitutions; requiring agreement between independent views restored correctness by abstaining, not by reconstructing truth. Binding/unbinding a single term is not exact arbitrary superposition recovery; GHRR matrix bundles were not unitary.

## Public E19 follow-up (opened 2026-11-24)

The public round log records a reproduction of the E18 baseline at [v1.0.1 commit](https://github.com/ScivizLabVienna/purehdc-agent/commit/6973da6efdecb64eafb5b6acc0f4b0d1551238ae), with nine host benchmark binaries completing and a digit-exact two-hop result. This was host reproduction, not ESP32-S3 validation. Several investigations explain the later insistence on exact checks and stronger baselines:

| Study | Finding | Limit |
| --- | --- | --- |
| [Sparse bit-pair associative index](../results/e19_tambp_curve.txt) | An independently checked recall arm recovered all exact and one-to-three-deletion cues for its tested seed and loads up to 100,000 rows. Random negative cues nevertheless produced 184 false positives out of 200 at that load in the 512-symbol universe. | A tested universe/threshold sensitivity, not a constant-time guarantee or an argument for using the same index on dense hypervectors. |
| Random indexing fallback ([r6–r7](../findings.md)) | The initial 0.667 AUC on crafted synonym-bridge queries did not replicate across projection draws; three ten-draw configurations averaged 0.457, 0.469 and 0.501. The initial go decision was withdrawn. | Draw-level variability invalidated an apparently strong within-draw interval. Keep lexical/exact-first for the tested task. |
| Repetition-gated replay ([E20](../findings.md)) | Consolidation reduced set bits 8,272,100 → 95,391 and retained recurring associations in one authored stream. It discarded every true one-off in a separate control (0/200 recall). | A capacity trade, not a general defense against memory contamination. |
| Self-replay and retrieval threshold ([E21b/E21c](../findings.md)) | Synthetic replay based only on what the store could already read did not improve deep-cue recall; changing the threshold moved the tested cliff. | Neither demonstrates self-improvement; any more permissive threshold needs a new false-positive check at realistic loads. |

The later v86 campaign continues the research questions, but is a separate checkpoint series, not another public semver tag.

## Before the handoff: v59 and v86

- **v59** examined randomized isolation of synthetic shared XOR faults, not HDC acceleration. It recovered 9/12 exact source graphs versus 3/12 for the passive comparator, but passive decoding made fewer errors (624 vs 649 out of 12,000 trials). The interventions assumed ideal suppression; the inference included a bounded approximation, and timing accounting was not matched. No field-sensor result follows.
- **v86** froze a finite grammar of 8,100 score pairs evaluated on 256 grid points, including 112 held-out points. Full-bank unanimity still gave wrong family-conditional results on all 64 arbitrary singleton-exception targets. The exception-aware arm abstained. The exact SMT arm marked timeouts unknown, not proofs; the v85 sanitizer suite was not fully rerun during the handoff. A record exists for these checkpoints, not a published replay for every intervening version.

## v86 onward: exact controls and a separate improvement track

v86 is the earliest indexed checkpoint of the follow-up campaign in this page, not another name for E18 or a published release. The intervening per-version trail is incomplete here; do not infer missing dates, artifact locations, or results. The table gives selected recorded checks. In the follow-up, optimized or approximate proposals are compared against an independent exact reference; authorizations, evidence identities and revisions belong to the result, not just its score.

| Checkpoint | Selected result | Interpretation and limitation |
| --- | --- | --- |
| v86–v112 | Native finite-bank controls matched 768 result rows excluding runtime. In one finite quotient experiment, 8,100 syntactic candidates collapsed to 2,603 signatures. | Equivalence was over that fixed bank. It does not imply general functional equivalence. Later retrieval remained mixed: BM25 scored 0.661676 vs 0.507112 for 2,048-bit HDC on the recorded SciFact run. No cross-corpus or semantic-retrieval win is claimed. |
| v113–v132 | Scoped proofs, signed Horn closure and temporal/planning controls tested wrong revision, role, source and missing evidence separately. The v125 deterministic acceptance gate was frozen for later replay. | Missing or unauthorized evidence is not falsehood; a passing result does not establish language understanding. Later comparator changes leave the gate unchanged. |
| v133–v147 | Expanded from authored cases to selected published tasks and datasets, including constrained planning, proof, time series, and retrieval. The v147 exact flat word search beat its trie comparator in all 24 recorded comparisons. | The stronger baseline can be simpler. Published fixtures and authored perturbations are both useful, but neither establishes an independently held-out program-level result. |
| v148–v149 | A v148 scoped proof experiment estimated 5.69× fewer operations for a particular 64-snapshot batch. A v149 native x86 check ran 1,296 measured cases; on the tiny 48-word-bank pilot, checked median word-search time was 3.17 ms for the baseline and 1.33 ms for the gated arm. | The first figure is a count, not elapsed speed. The second includes fresh per-call setup in a warm process and is not retained indexing, a general speedup, or an embedded result. |
| v150 | A separate serial x86 check on 64-scope diffuse repeated ProofWriter batches measured 7.489 → 4.821 ms checked median in a 32-pair 64-scope series; a single closure favored the scalar arm. A timed portfolio found 291 versus 285 timely verified results against its strongest fixed baseline at equal allocation count. | The portfolio gain was 2.11% by allocation, 1.25% per measured charged second, below the 5% program gate. Neither result shows inherited improvement. |
| v151 | Scoped ProofWriter dispatch: all 960 runs were verified by the cutoff. Two width/mask selectors made the same decisions as constant dispatch. A frozen history-based selector made different decisions but consumed 2.54% more elapsed time in the recorded run. Separately, exhaustive oriented witnesses on 958 UCI Tic-Tac-Toe Endgame boards showed that omitting the inverse orientation changed 4,680 witness-ID sets despite correct counts and verdicts. | Do not rank identical selectors by their timing jitter. A Boolean answer is not an evidence-identity certificate. Six cold replays passed; this checks reproducibility of the recorded work, not interruption-free hot resume or a new reliability claim. |

## Hardware and the remaining gate

The first on-device target is an [**ESP32-S3 Super Mini**](../ports/esp32s3/README.md), assuming no PSRAM until the physical board is identified. Start with fixed-size, integer-only C11 XOR bind/unbind, popcount/Hamming search and a static exact checker. A host test, a cross-compiled binary, a flashed firmware run and a sustained temperature/power measurement are separate milestones. No ESP32-S3 timing, memory, or power result is claimed here.

Recursive self-improvement (RSI) is **unverified**. For this research, a speedup or a better policy on one task is not RSI. The proposed gate requires multiple generations, inherited improvements to the improvement procedure itself, matched-budget rollback at the same state, and an independent fresh run on held-out mechanisms against strong fixed, iterative and one-shot comparators. Count setup, rejected candidates and independent checking; keep exactness and retained behavior. A cold replay of a winning transcript is not evidence that the procedure can improve its own future improvement ability.

## How to extend the history

Append each public run with a source revision, exact scope and fixture version, build environment, replay command, full baseline and negative controls, raw-output location and checksum. Mark results as deterministic replay, operation proxy, measured host elapsed time, embedded cross-build, or verified physical-board measurement. If code or data is not redistributable or not present, identify the gap rather than advertising public reproduction.
