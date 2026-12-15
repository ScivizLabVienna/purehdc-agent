# ESP32-S3 Super Mini: start here for physical testing

**Ready to test:** the standalone three-arm Hamming canary in this repo. It contains the assembly kernel, deterministic fixture, and independent C11 correctness check. **Not yet ready to test:** a full-stack assembly agent firmware image. This canary does not exercise the entire encoder → memory → reasoning → decision loop. Physical correctness and timing are still unmeasured.

## 1. Check the clone and host oracle (no hardware)

```sh
git clone https://github.com/ScivizLabVienna/purehdc-agent.git
cd purehdc-agent
git rev-parse HEAD
git status --short
REPO="$PWD"
p=ports/esp32s3
exe="$(mktemp)"
cc -std=c11 -O2 -Wall -Wextra -Wconversion -Wshadow -Werror -pedantic-errors \
   -I "$p/main" "$p/main/hdc_smoke.c" "$p/host_smoke.c" -o "$exe"
"$exe"
rm "$exe"
PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s "$p" -p test_board_log.py
```

Expect `HDC_PASS pairs=1024 queries=32 fixture=ffcc7911`. No dataset download, private archive, or device needed for this step.

## 2. Build the stock Zephyr image

Use a fresh Zephyr workspace following the [Zephyr setup guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html), in the same shell that defined `REPO`. Install Zephyr SDK **0.17.2** and set `ZEPHYR_SDK_INSTALL_DIR` to its install location; the tested Xtensa compiler is GCC **12.2.0**. Install release-appropriate Zephyr dependencies and Espressif flashing dependencies per the [Zephyr ESP32-S3 board guide](https://github.com/zephyrproject-rtos/zephyr/blob/413b789deb391d3a37d06b463288a5fe765ee57e/boards/espressif/esp32s3_devkitc/doc/index.rst). The source pin is deliberate; do not silently substitute current Zephyr main.

```sh
python3 -m venv "$HOME/.venvs/purehdc-zephyr"
. "$HOME/.venvs/purehdc-zephyr/bin/activate"
python -m pip install 'west==1.5.0'
west init -m https://github.com/zephyrproject-rtos/zephyr.git \
  --mr v4.2.0 "$HOME/purehdc-zephyr-ws"
cd "$HOME/purehdc-zephyr-ws"
west update
west zephyr-export
python -m pip install -r zephyr/scripts/requirements.txt
west blobs fetch hal_espressif
test "$(git -C zephyr rev-parse HEAD)" = 413b789deb391d3a37d06b463288a5fe765ee57e || { echo 'Unexpected Zephyr revision'; exit 1; }
# Set this to the actual SDK 0.17.2 install location.
export ZEPHYR_SDK_INSTALL_DIR=/absolute/path/to/zephyr-sdk-0.17.2
export ZEPHYR_TOOLCHAIN_VARIANT=zephyr
west build -b esp32s3_devkitc/esp32s3/procpu -d build-purehdc "$REPO/ports/esp32s3/zephyr"
west flash -d build-purehdc --context
sha256sum build-purehdc/zephyr/zephyr.{elf,bin}
```

The last `west flash --context` is information only, not a flash. A clean clone build with the above source pin and SDK linked successfully: FLASH 135,664 B, DRAM linker region 44,520 B; runner configured application image at 0x0, 4 MiB, DIO, 80 MHz. These are build properties, not device RAM/clock measurements. Record actual image hashes; exact bytes can vary with checkout path and tooling.

## 3. Preflight and flash a spare board

- Identify the actual ESP32-S3 module, flash density, USB route, and correct OS port. Disconnect unrelated boards. This target is a **DevKitC compile proxy**, specifically a native USB Serial/JTAG console and 4 MiB flash layout. If flash size or console route does not match, stop and record the mismatch. In particular ordinary USB-UART Tx/Rx does not carry the stock native-USB console. Do not select or reuse firmware for another project.
- Verify the silicon and flash capacity before considering a write. Use the esptool **4.8.1** vendored by this Zephyr HAL, from the Zephyr workspace: `python modules/hal/espressif/tools/esptool_py/esptool.py --chip esp32s3 --port PORT flash_id`. Close monitors first. This read-only probe may reset the board; use only the authorized spare. Do not upload the device's MAC or serial number. See the [Espressif boot-mode guide](https://docs.espressif.com/projects/esptool/en/latest/esp32s3/advanced-topics/boot-mode-selection.html) if the chosen board requires manual download mode.
- Only if physical testing and replacement of its existing firmware are authorized, known recoverable, and compatibility checks succeeded: `west flash -d build-purehdc --esp-device PORT`. Flashing overwrites the existing image. Do not use blanket erase or guess offsets; retain the runner output and the exact device/board profile. This repo does not authorize or perform the flash.
- Capture the [native USB Serial/JTAG console](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/usb-serial-jtag-console.html), starting before application output. Use raw text without per-line timestamps; the terminal setting is 115200. The app allows two seconds at startup. If USB re-enumerates, reconnect to the new matching port promptly; otherwise retain the incomplete run and try again. If it stays in download mode after a successful flash, release BOOT and power-cycle. A readable ROM string is not an application pass. An IDF image is not the three-arm benchmark.

## 4. Validate and report

Capture three separate cold starts, one file each, and keep failures. From any directory:

```sh
python3 "$REPO/ports/esp32s3/check_board_log.py" cold-start-1.log
```

Required per capture: one exact fixture marker, 24 ordered rounds of all three methods (72 batches, 256 scans each, digest `5ac1ca85`), and one completion marker with timer frequency. The checker rejects missing/repeated/malformed rows and detected faults. It checks contents, not hardware provenance; an emulator or synthetic tape is not device evidence. Compare both C baselines with assembly in the same round. Report batch ticks and convert with the logged `timer_hz`; do not call batch p95 per-query latency. Attach raw captures, failures, build/flash evidence, and board metadata using [HARDWARE_REPORT.md](HARDWARE_REPORT.md). Keep private identifiers out of the repo.

See [port details](README.md) and [research-only kernels](research/README.md) for what has and has not run. The same handoff should get a separate acceptance section when a full agent image actually exists.
