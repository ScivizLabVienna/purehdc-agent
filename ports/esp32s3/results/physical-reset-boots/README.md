# Physical ESP32-S3 Super Mini: three reset boots

All three methods passed the stock Hamming fixture (`ffcc7911`) on one ESP32-S3 rev v0.2 with 4 MiB embedded flash. Each native USB Serial/JTAG capture contains 24 ordered rounds of three methods, 256 scans per batch, with receipt `5ac1ca85`. The board stayed powered between RTS resets. These are not cold power cycles or a full-agent test.

| Method | Median batch time, first boot |
|---|---:|
| `c_word` | 25.13 ms |
| `c_group` | 30.90 ms |
| `assembly` | 19.53 ms |

Times use the firmware-reported 240 MHz timer. Assembly was 1.29 times as fast as `c_word`, the faster C baseline, comparing first-boot medians. These are batch timings, not per-query latencies.

Tested source: `5144eb255df1946a33ec6f75a910927e4df3e437`. Zephyr v4.2.0 (`413b789deb391d3a37d06b463288a5fe765ee57e`), SDK 0.17.2, west 1.5.0, target `esp32s3_devkitc/esp32s3/procpu`. Image SHA-256: `f79f2b747c101998a9a46eb25ea1232eb58f9c66df9e04a70b0a4dd5c1d7fec9`.

Recheck the raw serial captures from the repository root:

```sh
for f in ports/esp32s3/results/physical-reset-boots/reset-*.log; do
  python3 ports/esp32s3/check_board_log.py "$f" || exit 1
done
```
