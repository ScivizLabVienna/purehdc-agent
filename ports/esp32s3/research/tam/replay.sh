#!/bin/sh
set -eu
cd "$(dirname "$0")"
: "${XTENSA_PREFIX:?absolute target compiler prefix minus -gcc}"
: "${QEMU_XTENSA:?absolute Espressif QEMU binary}"
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT HUP INT TERM
compile() {
 "$XTENSA_PREFIX-gcc" -Os -ffreestanding -fno-stack-protector -nostdlib -Wl,-T,replay.ld start.S "$1" "$2" -o "$3"
}
for opt in 0 2 3; do
 cc -std=c11 -O"$opt" -Wall -Wextra -Werror -pedantic -fsanitize=undefined -DHOST_MODEL check.c -o "$dir/host"
 "$dir/host" | grep -Fx '54414d31 00000000 00008900 00002494 00004765 00000d06 7746673e 00002000 00000000 00000000 feedc0de'
done
compile check.c witness.S "$dir/valid.elf"
sed -e 's/and a6, a6, a9/or a6, a6, a9/' -e 's/and a7, a7, a10/or a7, a7, a10/' witness.S >"$dir/pooled.S"
compile check.c "$dir/pooled.S" "$dir/pool.elf"
sed 's/if(expected_rev==revision)/if(1)/' check.c >"$dir/no-rev.c"
compile "$dir/no-rev.c" witness.S "$dir/no-rev.elf"
mkdir -p logs
run() {
 t=${QEMU_WAIT:-4}
 (sleep "$t"; printf 'xp /11wx 0x3fca0000\nquit\n') |
   timeout "$((t+6))" "$QEMU_XTENSA" -M esp32s3 -smp 2 -display none -monitor stdio -serial none -nic none -kernel "$dir/$1.elf" >"logs/$2.raw" 2>&1
 grep -a '^000000003fca00[012]0:' "logs/$2.raw" | tr -d '\r' | cut -d: -f2 | xargs
}
good='0x54414d31 0x00000000 0x00008900 0x00002494 0x00004765 0x00000d06 0x7746673e 0x00002000 0x00000000 0x00000000 0xfeedc0de'
for n in 1 2 3; do
 x=$(run valid valid-"$n"); test "$x" = "$good"; printf 'PASS %s %s\n' "$n" "$x"
done
for m in pool no-rev; do
 x=$(run "$m" "$m")
 case "$x" in '0x54414d31 0x00000007 '*) printf 'REFUSED %s %s\n' "$m" "$x";; *) exit 1;; esac
done
"$XTENSA_PREFIX-gcc" --version | head -1
"$QEMU_XTENSA" --version | head -1
