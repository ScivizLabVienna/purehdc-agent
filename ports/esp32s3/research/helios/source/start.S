.section .text.start,"ax",@progbits
.global _start
.type _start,@function
_start:
    movi a0, 0
    wsr a0, WINDOWBASE
    movi a0, 1
    wsr a0, WINDOWSTART
    movi a0, 0x4000f
    wsr a0, PS
    rsync
    movi a1, 0x3fcc0000
    call8 replay_main
1:  j 1b
