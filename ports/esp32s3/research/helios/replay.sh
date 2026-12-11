#!/bin/sh
set -eu
cd "$(dirname "$0")"
: "${XTENSA_PREFIX:?Set absolute cross compiler path without -gcc}"
: "${QEMU_XTENSA:?Set absolute Espressif QEMU binary}"
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
for opt in 0 2 3; do
 cc -std=c11 -O"$opt" -Wall -Wextra -Werror -pedantic -fsanitize=undefined -DHOST source/test.c -o "$d/host"
 "$d/host"
done
test "$(grep -c HIGH_PLANE source/bundle.S)" = 1
sed '/HIGH_PLANE/s/xor a9, a9, a10/xor a9, a9, a9/' source/bundle.S > "$d/mutant.S"
compile() {
 "$XTENSA_PREFIX-gcc" -Os -ffreestanding -fno-stack-protector -nostdlib -Wl,-T,source/replay.ld source/start.S source/test.c "$1" -o "$2"
}
compile source/bundle.S "$d/valid.elf"
compile "$d/mutant.S" "$d/mutant.elf"
run(){
 (sleep 3; printf 'xp /10wx 0x3fca0000\nquit\n') | timeout 10 "$QEMU_XTENSA" -M esp32s3 -smp 2 -display none -monitor stdio -serial none -nic none -kernel "$1" > "$2" 2>&1
 grep -a '^00000000' "$2" | tr -d '\r' | cut -d: -f2 | xargs
}
good='0x42554e44 0x00000000 0x00002823 0x00000000 0x00000000 0x00000000 0x00000000 0x00000000 0xe8e2f79b 0xfeedc0de'
for i in 1 2 3; do
 r=$(run "$d/valid.elf" "logs/valid-$i.raw");printf '%s\n' "$r";test "$r" = "$good"
done
r=$(run "$d/mutant.elf" logs/mutant.raw);printf '%s\n' "$r"
case "$r" in
'0x42554e44 0x00000007 0x00000804 0x00000010 0xffffffff 0x00000000 0x00000000 0x00000000 '*) ;;
*) exit 7;;
esac
