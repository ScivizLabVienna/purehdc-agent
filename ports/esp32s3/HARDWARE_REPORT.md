# ESP32-S3 Super Mini test report (copy for each setup)

- Test scope: standalone Hamming canary / future full agent (choose; do not infer one from the other)
- Board marking/revision, chip variant, flash size, PSRAM (absent/unverified as applicable), verified USB route (native or bridge); omit unique identifiers
- Firmware git full SHA and clean/dirty status; any overlay/config changes; Zephyr, west, SDK/compiler and esptool versions
- SHA-256 of flashed build image files; attach build and flash logs and linker/map size summary; note exact firmware/bootloader/profile
- Power source/cable, console port type, actual configured CPU/timer and relevant temperature (if measured); redact personal paths/serial numbers before publication
- Host oracle receipt; independent parser tests
- Three cold-power-cycle raw captures (one file each); validation output for each, plus any failures, reset reasons, or truncated captures
- Compare each assembly batch to both C batches in its own round; report each run's medians and p95 in ticks, and use logged timer_hz for time conversions. Keep per-query latency, energy, free RAM, and stack high-water blank unless separately measured.
- Coverage outcome: host oracle / clean link / flash / real boot / exact fixture / timing, individually PASS, FAIL, or NOT RUN
- Workarounds and differences; do not silently substitute emulator logs or combine separate captures.
