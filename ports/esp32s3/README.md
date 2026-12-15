# ESP32-S3 Super Mini hardware prototype

**Physical test handoff:** [clean-clone build, flash preflight, validation and report template](HARDWARE_HANDOFF.md).

Start with one spare board. The hot Hamming-distance kernel is handwritten Xtensa LX7 assembly; the experiment driver, bank scan, trusted reference and serial reporting remain C. This is a fixed-memory prototype of an HDC primitive, not a port of the whole agent. No Wi-Fi, Bluetooth, PSRAM, heap allocation in the kernel, or floating point in the prototype logic.

**Verified so far:** strict host C11 and undefined-behavior checks matched the coordinate oracle at `-O0/-O2/-O3`; the Zephyr ESP32-S3 image containing the assembly linked. The scalar assembly was also checked in bare-metal QEMU and in a separate full SPI-flash Zephyr v4.5 UART correctness build. The original timed emulator wrapper stalled. Neither board boot nor target timing has been measured on physical hardware. See [tested research arms](research/README.md) and [deployment distinctions](../../docs/LATEST_RESULTS.md#esp32-s3-assembly-firmware-emulation-and-look-ahead).

## 1. Run the independent host reference

From this directory:

```sh
exe="$(mktemp)"
cc -std=c11 -O2 -Wall -Wextra -Wconversion -Wshadow -Werror -pedantic-errors -I main main/hdc_smoke.c host_smoke.c -o "$exe"
"$exe"
rm "$exe"
```

Expected: `HDC_PASS pairs=1024 queries=32 fixture=ffcc7911`. Two C implementations match every one of the 1,024 distances against a coordinate-by-coordinate oracle. The fixture has 32 vectors and 32 queries of 1,024 bits, uses 8,192 B of static fixture data, and includes duplicates, complements, zeros, and a final-word top-bit probe. Equal distances choose the lowest index. On ESP32-S3 the same oracle also checks all assembly distances before timing. The receipt is deterministic, not cryptographic.

## 2. Build the first board image

The tested image uses the Zephyr ESP32-S3 DevKitC PROCPU target as a **compile/link proxy** plus a native USB Serial/JTAG and 4 MiB flash overlay. Before using a Super Mini, confirm the specific board and flash variant, and whether its connector exposes native USB. Do not select an occupied board or assume that a working image for another board used the right flash map. Use the board's documented BOOT/RESET procedure if auto-download does not work. ESP-IDF has its own native USB and UART routes; this overlay is not proof of the Super Mini's USB wiring.

Use an initialized [Zephyr workspace and SDK](https://docs.zephyrproject.org/latest/develop/getting_started/index.html). The receipt below pins the version that built. Starting from that workspace:

```sh
# Substitute the absolute path to this directory.
west build -b esp32s3_devkitc/esp32s3/procpu -d build-purehdc /path/to/ports/esp32s3/zephyr
# Only after checking the chosen spare board and its port:
west flash -d build-purehdc --esp-device PORT
```

Open the matching native USB serial port and capture one complete log after reset. A full valid run prints one `HDC_PASS` followed by 24 rounds of three `BATCH` lines and one `BENCH_PASS`. Missing or wrong receipts, any `HDC_FAIL`/`BENCH_FAIL`, an incomplete log, or a watchdog reset do not count as a pass. Ask the physical hardware operator to capture three cold starts first. Record the board variant, actual flash, firmware/source revision, clock/configuration and device temperature/conditions if measured. Do not publish serial numbers or unrelated console output.

### What the benchmark compares

1. C per-word software bit count.
2. C using the assembly's same 16+16 grouped arithmetic.
3. Handwritten Xtensa assembly (windowed calling convention, aligned 32-bit loads).

Counting eight bits per byte in 16 words produces at most 128 per lane before reduction, so the byte accumulators cannot carry into neighbors. Do not combine 32 words into one set of byte totals: the theoretical maximum is 256, enough to overflow. The assembly and both C kernels are in the same linked flash-text region in the checked image. Compiler optimizations and call costs are part of the end-to-end search comparison; ports may create different code layout.

All six arm orders appear four times. Each result is one batch of 256 complete scans, including the result digest but excluding printing, startup and the independent oracle. The expected per-batch receipt is `5ac1ca85`. `cycles` are elapsed Zephyr hardware timer ticks from `k_cycle_get_32()`; convert using the logged `timer_hz`, not an assumed CPU GHz. Batch median/p95 and matched-round arm differences are useful; these are neither per-query p95 nor energy. Do not claim a sustained win until it repeats across cold starts with the same clock, build and exactness. Retain all raw serial outputs, including failures.

## Cross-build receipt (not hardware)

- Zephyr revision `413b789deb391d3a37d06b463288a5fe765ee57e`, Zephyr SDK `0.17.2`, Xtensa GCC `12.2.0`.
- Linked `elf32-xtensa-le`; inspected the assembly symbol and its `entry`, `loop` and `retw` instructions. Serial controller enabled, flash configured for 4 MiB, PSRAM/BT/Wi-Fi disabled in the build config.
- One generated image: 135,664 B; Espressif `image_info` checksum valid. Linker reports 44,520 B in its DRAM region, with the bank and queries taking 8,192 B of that. This is a build-carried memory figure, not measured free RAM, max stack, or power.
- An optional ESP-IDF adapter is included for v5.4.1 (`idf.py set-target esp32s3`, `idf.py build`, `idf.py size`). It is **not link-validated** here. It checks all three paths before reporting a single C workload timing, so use Zephyr for the three-arm comparison.

[Primary references and transfer limits](../../docs/SOURCES.md)
