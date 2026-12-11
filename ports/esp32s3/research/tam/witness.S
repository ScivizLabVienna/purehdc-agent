#ifndef __XTENSA_WINDOWED_ABI__
#error "Requires Xtensa windowed ABI"
#endif
/* void witness_and64(out[2], rows[n], n, scope[2]);
 * Every row is a two-word bitmap in the exact same immutable record namespace.
 * n=0 is deliberately refused (empty output). The caller validates scope/revision
 * and binds the catalogue; this routine is not a trusted proof by itself. */
    .section .text.witness_and64,"ax",@progbits
    .p2align 2
    .global witness_and64
    .type witness_and64,@function
witness_and64:
    entry a1, 32
    movi.n a6, 0
    movi.n a7, 0
    beqz.n a4, .Ldone
    l32i.n a6, a5, 0
    l32i.n a7, a5, 4
    loop a4, .Ldone
    l32i.n a8, a3, 0
    l32i.n a9, a8, 0
    l32i.n a10, a8, 4
    and a6, a6, a9
    and a7, a7, a10
    addi.n a3, a3, 4
.Ldone:
    s32i.n a6, a2, 0
    s32i.n a7, a2, 4
    retw.n
    .size witness_and64, .-witness_and64
