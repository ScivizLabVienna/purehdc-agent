# Sources and how they were used

This page separates source claims from project results. References support the specific uses listed below, not the broader performance or deployment of Pure-HDC. Inspired controls are not paper reproductions unless identified as such.

## Foundations and benchmarks

| Primary source | Use in this project |
| --- | --- |
| [Kanerva (2009), *Hyperdimensional Computing*](https://doi.org/10.1007/s12559-009-9009-8), [author-hosted PDF, p. 143](https://redwood.berkeley.edu/wp-content/uploads/2018/08/Cogn-Comput-2009-Kanerva.pdf#page=5) | Defines binary Hamming distance as “the number of places at which two binary vectors differ.” The ESP32-S3 fixture implements this definition; no paper speed figure is transferred. |
| [*Creating Intelligence: A Computational Foundation for AGI*](https://arxiv.org/abs/2606.31819) | Topological associative memory (TAM) candidate. The project separately tests clean lookup, cue repair, and incorrect acceptance of previously unseen combinations. The article does not establish exact source identity. |
| [Maharana et al. (2024), LoCoMo](https://arxiv.org/abs/2402.17753) | Long-conversation benchmark family behind the E17 episodic retrieval question. The E17 results in the history are project measurements, not leaderboard scores from this paper. |
| [Wadden et al. (2020), SciFact](https://arxiv.org/abs/2004.14974) | Published scientific claim-verification data; the cited project comparison measures corpus retrieval, not the entire verification task. |
| [Tafjord et al. (2021), ProofWriter](https://arxiv.org/abs/2012.13048), [publisher project](https://allenai.org/data/proofwriter) | Authored logic theories and proof/label data. Preserve their declared semantics and separately identify project-generated scope, revision, or authorization perturbations. |
| [Aha (1991), UCI Tic-Tac-Toe Endgame](https://doi.org/10.24432/C5688J) | Source boards for the symmetry control; witness identities and rotated boards are the project's derived tests. |
| [Farama MiniGrid / BabyAI documentation](https://minigrid.farama.org/environments/babyai/) | Source environments for bounded planning under partial observation. Report exact environment ID, version, observation model and seeds with replay. |
| [Cassandra's POMDP examples](https://www.pomdp.org/examples/) and [SILSO monthly sunspot numbers](https://www.sidc.be/SILSO/datafiles) | Source inputs for temporal evidence tests. Generated revisions and occlusions are marked synthetic; neither experiment is a forecast. |

## Recent research and precise transfer boundaries

| Primary source | Proposed or tested transfer |
| --- | --- |
| [THDC, arXiv:2602.00116](https://arxiv.org/abs/2602.00116) | Tested integer selection as a separate transfer, not the authors' trainable encoder or a reproduction of their learning method. Direct prototypes remain necessary controls. |
| [*Superposed Inference for Hyperdimensional Computing*](https://arxiv.org/abs/2609.32320) | Authors report 2.01× measured Pi 5 speedup with a 2.26 percentage-point mean accuracy loss. Shared encoding with exact fallback is a candidate; these are neither Pure-HDC nor ESP32-S3 measurements. |
| [*Attention as Binding*](https://arxiv.org/html/2512.14709v1) | Separate exact record scope from approximate superposition and require recovery certificates. No claim that HDC generally replaces neural attention. |
| [HELIOS, arXiv:2612.15743v1, §§III.B.2 and IV.A](https://arxiv.org/html/2612.15743v1) | Authors explicitly note that majority-of-three trees can lose counts. The project's separate finite test recomputes exact majority from bounded counts plus parity. Synthesized/scaled hardware comparison is not measured silicon or an ESP32-S3 result. |
| [OrbitA, arXiv:2612.16741v1](https://arxiv.org/html/2612.16741v1) | Proven reward symmetry motivates reusing only invariant answers; preserving witness IDs requires a correct inverse transformation. No neural gradient estimator is added to the exact runtime. |
| [Boundary Profile DP, arXiv:2612.16720v1](https://arxiv.org/html/2612.16720v1) | Tests complete downstream compatibility, not a count of possibilities. Project's separate authored mask experiment compared one million cases against exact enumeration; no elapsed-time gain inferred. |
| [vCheck, arXiv:2612.15803v1, §4.5](https://arxiv.org/html/2612.15803v1#S4.SS5) | Same bytes, complete application state, and continued execution are different gates. The paper’s theorem assumes the same future nondeterministic choices; it does not upgrade existing cold replays to hot continuation. |
| [AIDE², arXiv:2609.26457](https://arxiv.org/html/2609.26457v1#S3.SS6) | Same-start controls distinguish improving a research product from improving the ability to improve later. The Pure-HDC acceptance gate is a separate project protocol. |

## Embedded target sources

- Espressif, [ESP32-S3 technical reference manual](https://www.espressif.com/sites/default/files/documentation/esp32-s3_technical_reference_manual_en.pdf), chapter 1, Processor Instruction Extensions. The first hand-written candidate is scalar Xtensa; a separate PIE follow-up has functional QEMU evidence, not a hardware gain. In §1.8.88 the aligned vector load “forces the lower 4 bits of the access address in register as to 0”; a later PIE path must require 16-byte alignment or fall back safely. There is 128-bit XOR, but we did not find a direct vector popcount.
- Espressif, [ESP-IDF v5.4.1 USB Serial/JTAG console](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32s3/api-guides/usb-serial-jtag-console.html) and [ESP32-S3 memory allocation](https://docs.espressif.com/projects/esp-idf/en/release-v5.4/esp32s3/api-reference/system/mem_alloc.html). Native USB requires appropriate board wiring. Static fixture size, actual board free memory, and RTOS overhead are different measurements.
- Espressif’s [Xtensa ISA documentation](https://github.com/espressif/xtensa-isa-doc) and [GCC Xtensa options](https://gcc.gnu.org/onlinedocs/gcc-11.1.0/gcc/Xtensa-Options.html) describe the core instructions and windowed ABI. The programmable core’s ESP32-S3 configuration has no scalar POPC. A compiler probe emitted a call to `__popcountsi2`, so a builtin-only comparison is not the strongest C test.
- Zephyr, [ESP32-S3-DevKitC-1 board documentation](https://docs.zephyrproject.org/latest/boards/espressif/esp32s3_devkitc/doc/index.html). The DevKitC build target is a toolchain proxy for ESP32-S3, not evidence that the Super Mini board already booted.

## Related order and depth research

- [Rodkin et al.](https://arxiv.org/html/2508.16745v3), [GHRR](https://arxiv.org/html/2405.09689v2), [qFHRR](https://arxiv.org/html/2604.25939v1), [XL-HD](https://arxiv.org/html/2605.24788v1), and [wave-geometric embedding](https://arxiv.org/abs/2604.22863): the [CA benchmark](../ports/esp32s3/research/ca-depth/README.md) distinguishes order-sensitive encoding, bounded recurrence, and what is actually learned.
- [Pinned nativehdc sources and results](LATEST_RESULTS.md#related-project-nativehdc): learned scalar phase attention and separately supplied oracle graph hops are not a learned noncommutative assembly rollout.
