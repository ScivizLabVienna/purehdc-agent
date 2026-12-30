# Independent recorded-data audit (2026-12-30)

Reviewed `Dot.md`, `README.md`, the main C sources and report sources, both main raw data CSVs, both summaries, the paired differences and the exploratory directory. All 24 archive file entries match their standalone uncompressed sizes and CRC32 values (the ZIP has an additional directory entry); `Dot.md` is separate. Seven exploratory CSVs contain 3,264 records; these are development runs, not independent confirmation.

## Recalculation

Independently reaggregated 5,760 first-run and 6,912 repeat records, all unique by seed, method and budget. All 135 first-run and 162 repeat summary rows match every reported field. The recorded stratified paired differences and all 15 percentile intervals from the stated 2,000 resamples also match exactly. This is a recalculation of supplied observations; no C benchmark or new CPU timing was executed.

| Condition | Detector matched coverage | Primitive matched coverage | Other comparison |
|---|---:|---:|---:|
| First, overall, 2 ms | 67.285% | 65.567% | — |
| Repeat, overall, 1 ms | 51.094% | 55.054% | Guided splice 48.366% |
| Repeat, overall, 2 ms | 65.415% | 66.007% | — |
| First, eight slots, 2 ms | 37.087% | 34.196% | Guided sample (128) 37.912% |
| Repeat, eight slots, 2 ms | 36.313% | 34.446% | Guided sample (128) 36.612%; (512) 36.706% |

Repeat detector precision/recall are 50.403%/45.951% for exact spans on supplied demonstrations. In the 1 ms repeat paired analysis, detector minus guided splice is +2.727 percentage points (reported 95% resampling interval +0.755 to +4.807); detector minus primitive is −3.960 points (−5.772 to −2.122). At 2 ms detector minus primitive is −0.591 points (−1.991 to +0.785), consistent with failure to reproduce the first-run overall lead. Repeat shifted coverage at 2 ms is 61.681% detector versus 66.469% primitive. The eight-slot subset has a repeatable positive descriptive difference against primitive, not a simultaneous win against guided sample controls.

## Scope

The detector uses authored substring/context scoring on supplied raw traces and no labeled internal boundaries or motif lengths. Exact span metrics are in-sample, overlapping occurrences, not held-out complete parsing or inferred causal structure. Coverage is one shared traversal over unique endpoints, not independent task success; matched and shifted endpoint sets may overlap. The timing allowance includes mining, macro verification and incremental edge checks, but the full primitive replay audit, generation and scoring occur outside the clock. Thus neither end-to-end latency nor matched cumulative persistent-learning cost is established. The recorded resampling intervals are conditional on the specified 16 strata, do not address timing drift or multiple comparisons, and are not an independent hardware replication. There is no HDC/JEPA model, proven autonomous mathematical abstraction or general reasoning result. Original artifacts and all negative results remain unchanged.
