#ifndef __XTENSA_WINDOWED_ABI__
#error windowed ABI required
#endif
/* int bundle(const uint32_t *votes, unsigned n, uint32_t out[2]).
 * The n input words are n votes for 32 parallel coordinates; n=1..31.
 * Strict majority and explicit ties; invalid counts return 1, no output write.
 * Each bit of p0..p4 is an independent exact counter. */
.macro STEP p
    and a11, \p, a10
    xor \p, \p, a10
    mov.n a10, a11
.endm
.macro COMPARE p
    extui a12, a3, 0, 1
    beqz.n a12, 1f
    and a10, a10, \p
    and a11, a11, \p
    j 2f
1:
    or a10, a10, \p
    xor a12, \p, a13
    and a11, a11, a12
2:
    srli a3, a3, 1
.endm
.text
.p2align 2
.global bundle
.type bundle,@function
bundle:
    entry a1, 32
    beqz a3, .Linvalid
    movi a12, 31
    bltu a12, a3, .Linvalid
    movi.n a5, 0
    movi.n a6, 0
    movi.n a7, 0
    movi.n a8, 0
    movi.n a9, 0
    loop a3, .Lsum
    l32i.n a10, a2, 0
    addi.n a2, a2, 4
    STEP a5
    STEP a6
    STEP a7
    STEP a8
    xor a9, a9, a10  /* HIGH_PLANE */
.Lsum:
    extui a14, a3, 0, 1
    srli a3, a3, 1
    movi.n a10, 0
    movi.n a13, -1
    mov.n a11, a13
    COMPARE a5
    COMPARE a6
    COMPARE a7
    COMPARE a8
    COMPARE a9
    movnez a11, a3, a14  /* a3 is now zero */
    s32i.n a10, a4, 0
    s32i.n a11, a4, 4
    movi.n a2, 0
    retw.n
.Linvalid:
    movi.n a2, 1
    retw.n
.size bundle,.-bundle
