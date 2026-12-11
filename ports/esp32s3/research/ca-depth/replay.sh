#!/bin/sh
set -eu
cd "$(dirname "$0")"
: "${XTENSA_PREFIX:?absolute target compiler prefix minus -gcc}"
: "${QEMU_XTENSA:?absolute Espressif QEMU binary}"
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT HUP INT TERM
mkdir -p logs
host='43413230 00000000 0000705c 00000283 00000059 00000004 0000000a a04a0e42 00008000 999da1ac feedc0de'
for opt in 0 2 3; do
 cc -std=c11 -O"$opt" -Wall -Wextra -Werror -pedantic -fsanitize=undefined -DHOST_MODEL check.c -o "$dir/host"
 "$dir/host" | grep -Fx "$host"
done
compile() {
 "$XTENSA_PREFIX-gcc" -Os -ffreestanding -fno-stack-protector -nostdlib -Wl,-T,replay.ld start.S check.c "$1" -o "$2"
}
compile ca.S "$dir/valid.elf"
sed '/INJECT_LEFT_WRAP/d' ca.S >"$dir/clipped.S"
compile "$dir/clipped.S" "$dir/mutant.elf"
run() {
 t=${QEMU_WAIT:-3}
 (sleep "$t"; printf 'xp /11wx 0x3fca0000\nquit\n') |
   timeout "$((t+6))" "$QEMU_XTENSA" -M esp32s3 -smp 2 -display none -monitor stdio -serial none -nic none -kernel "$dir/$1.elf" >"logs/$2.raw" 2>&1
 grep -a '^000000003fca00[012]0:' "logs/$2.raw" | tr -d '\r' | cut -d: -f2 | xargs
}
good=$(printf '%s\n' "$host" | sed -E 's/([0-9a-f]{8})/0x\1/g')
for n in 1 2 3; do
 x=$(run valid valid-"$n"); test "$x" = "$good"; printf 'PASS %s %s\n' "$n" "$x"
done
x=$(run mutant mutate-boundary)
case "$x" in '0x43413230 0x00000007 '*) printf 'REFUSED boundary %s\n' "$x";; *) exit 1;; esac
"$XTENSA_PREFIX-gcc" --version | head -1
"$QEMU_XTENSA" --version | head -1
