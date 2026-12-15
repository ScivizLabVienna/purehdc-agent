# Physical ESP32-S3 kernel trials

One Super Mini, reset boots (not power cycles), Zephyr 4.2.0 and SDK 0.17.2. These are isolated kernels, not full-agent timings.

**Majority and ties:** one capture, 63,488 unique paired measurements with identical majority and tie masks. Median scalar C: 5,592 ticks; bit-plane assembly: 326 ticks. Reference digest `e8e2f79b`. The START/clock line was not captured; times are not converted. Image SHA-256 `252e98719cf976d152648fee337a2d1245a5b5070f5fd860c447a26302b73ef3`.

**Indexed lookup:** 3 reset captures, each 30 counterbalanced rounds, all methods returned receipt `213c52ba`. Median setup plus 256 queries across all rounds: posting-only **0.274 ms**, direct scan **0.819 ms**, proposal plus exact **1.480 ms** at the reported 240 MHz. Incremental index storage: 128, 0, and 384 bytes respectively. Posting-only wins for this fixed 64-record catalogue, 16 features and full scope. These are C lookup implementations, not a timing of the freestanding assembly witness. Input generation and scalar reference checks are outside the timed batch except deterministic query generation and result hashing. An earlier UART0 build produced no USB output; the measured image uses the native USB console. SHA-256 `5b4af6330049a6a1e54d0693853b526b5f25e5b9cc09faecf8b01cf1c05e6866`.

Raw serial captures are included (majority capture gzip-compressed). Run `python ports/esp32s3/research/tam/zephyr/verify.py <capture>` on each TAM capture. Build either app with `west build -b esp32s3_devkitc/esp32s3/procpu <app-directory>` in the pinned workspace.
