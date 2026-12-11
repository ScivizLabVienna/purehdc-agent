#ifndef __XTENSA_WINDOWED_ABI__
#error "This ESP32-S3 kernel requires the Xtensa windowed calling convention"
#endif
/* unsigned purehdc_s3_hamming1024(const uint32_t *a, const uint32_t *b);
 * ESP32-S3 Xtensa LX7 windowed ABI. Both pointers read 32 aligned words.
 * An 8-bit lane counts 16*8 <= 128 bits before collapse (no cross-lane carry).
 * This function uses no memory writes or calls beyond architectural ENTRY/RETW.
 */
    .section .text.purehdc_s3_hamming1024,"ax",@progbits
    .literal_position
    .literal .Lpair, 0x55555555
    .literal .Lquad, 0x33333333
    .literal .Lbyte, 0x0f0f0f0f
    .p2align 2
    .global purehdc_s3_hamming1024
    .type purehdc_s3_hamming1024,@function
purehdc_s3_hamming1024:
    entry   a1, 32
    l32r    a4, .Lpair
    l32r    a5, .Lquad
    l32r    a6, .Lbyte
    movi.n  a10, 16
    movi.n  a11, 0
    movi.n  a12, 2
.Lblock:
    movi.n  a7, 0
    loop    a10, .Lsum
    l32i.n  a8, a2, 0
    l32i.n  a9, a3, 0
    addi.n  a2, a2, 4
    addi.n  a3, a3, 4
    xor     a8, a8, a9
    srli    a9, a8, 1
    and     a9, a9, a4
    sub     a8, a8, a9
    srli    a9, a8, 2
    and     a8, a8, a5
    and     a9, a9, a5
    add.n   a8, a8, a9
    srli    a9, a8, 4
    add.n   a8, a8, a9
    and     a8, a8, a6
    add.n   a7, a7, a8
.Lsum:
    extui   a8, a7, 0, 8
    extui   a9, a7, 8, 8
    add.n   a11, a11, a8
    add.n   a11, a11, a9
    extui   a8, a7, 16, 8
    extui   a9, a7, 24, 8
    add.n   a11, a11, a8
    add.n   a11, a11, a9
    addi.n  a12, a12, -1
    bnez    a12, .Lblock
    mov.n   a2, a11
    retw.n
    .size purehdc_s3_hamming1024, .-purehdc_s3_hamming1024
