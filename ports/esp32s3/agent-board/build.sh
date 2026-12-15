# Portable workload builder. Set PUREHDC_ROOT, AGENT_BUILD_DIR, AGENT_EVIDENCE_DIR;
# source the Zephyr environment and invoke through the local WSL wrapper.
set -euo pipefail
: "${PUREHDC_ROOT:?set path to purehdc-board-trial}"
: "${AGENT_BUILD_DIR:?set isolated build directory}"
: "${AGENT_EVIDENCE_DIR:?set evidence output directory}"
APP="$PUREHDC_ROOT/ports/esp32s3/agent-board"
mkdir -p "$AGENT_BUILD_DIR" "$AGENT_EVIDENCE_DIR"
set +e
cc -O2 -std=c11 -Wall -Wextra -I"$PUREHDC_ROOT/include" "$APP/host_test.c" "$PUREHDC_ROOT/src/algebra/hv_binary.c" "$PUREHDC_ROOT/src/tam/store.c" -lm -o "$AGENT_BUILD_DIR/chain-host-test"
rc=$?
if [ "$rc" -eq 0 ]; then "$AGENT_BUILD_DIR/chain-host-test"; rc=$?; fi
printf 'HOST_TEST_RC=%s\n' "$rc" > "$AGENT_EVIDENCE_DIR/agent-chain-host.txt"
if [ "$rc" -ne 0 ]; then echo 'AGENT_DONE status=FAIL stage=host-test' | tee "$AGENT_EVIDENCE_DIR/agent-chain-build.txt"; exit "$rc"; fi
set -e
set +e
west build -p always -b esp32s3_devkitc/esp32s3/procpu -d "$AGENT_BUILD_DIR/build" "$APP" -- -DPUREHDC_ROOT="$PUREHDC_ROOT" -DPUREHDC_INCLUDE_DIR="$PUREHDC_INCLUDE_DIR" > "$AGENT_EVIDENCE_DIR/agent-chain-build.txt" 2>&1
rc=$?
if [ "$rc" -eq 0 ]; then
 cp "$AGENT_BUILD_DIR/build/zephyr/zephyr.bin" "$AGENT_EVIDENCE_DIR/agent-chain.bin"
 cp "$AGENT_BUILD_DIR/build/zephyr/zephyr.elf" "$AGENT_EVIDENCE_DIR/agent-chain.elf"
 cp "$AGENT_BUILD_DIR/build/zephyr/zephyr.map" "$AGENT_EVIDENCE_DIR/agent-chain.map"
 cp "$AGENT_BUILD_DIR/build/zephyr/runners.yaml" "$AGENT_EVIDENCE_DIR/agent-chain.runners.yaml"
 cp "$AGENT_BUILD_DIR/build/zephyr/.config" "$AGENT_EVIDENCE_DIR/agent-chain.config"
 sha256sum "$AGENT_EVIDENCE_DIR/agent-chain.bin" > "$AGENT_EVIDENCE_DIR/agent-chain.sha256"
 echo 'AGENT_DONE status=BUILD_PASS scope=decoded-output-chain-alternative-path-abstention' | tee -a "$AGENT_EVIDENCE_DIR/agent-chain-build.txt"
else
 echo 'AGENT_DONE status=FAIL stage=zephyr-build' | tee -a "$AGENT_EVIDENCE_DIR/agent-chain-build.txt"
 exit "$rc"
fi

