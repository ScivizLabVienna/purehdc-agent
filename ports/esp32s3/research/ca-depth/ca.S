#ifndef __XTENSA_WINDOWED_ABI__
#error "Requires Xtensa windowed ABI"
#endif
/* uint32_t ca20(uint32_t state, uint32_t reversed_index_rule)
 * Bit i is cell i, periodic n=20. Assembly input table associates
 * window integer with left-neighbor bit at its least significant end.
 * The caller bit-reverses the convention of the paper's five-bit index. */
    .section .text.ca20,"ax",@progbits
    .p2align 2
    .global ca20
    .type ca20,@function
ca20:
    entry a1, 32
    slli a6, a2, 2
    srli a7, a2, 18
#ifndef CA_DROP_LEFT_WRAP
    or a6, a6, a7   /* INJECT_LEFT_WRAP */
#endif
    extui a7, a2, 0, 2
    slli a7, a7, 22
    or a6, a6, a7
    movi.n a4, 0
    movi.n a5, 1
    movi.n a9, 20
    loop a9, .Ldone
    extui a7, a6, 0, 5
    ssr a7
    srl a8, a3
    bbci a8, 0, .Lzero
    or a4, a4, a5
.Lzero:
    slli a5, a5, 1
    srli a6, a6, 1
.Ldone:
    mov.n a2, a4
    retw.n
    .size ca20, .-ca20
