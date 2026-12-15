#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
#include <string.h>

#define CASES 32
#define ROUNDS 64
static uint32_t votes[31], bitplane[2], scalar[2];
extern int bundle(const uint32_t *, unsigned, uint32_t [2]);
static volatile uint32_t sink;
extern volatile uint32_t output[12];
extern void replay_main(void);

/* Independent scalar oracle: count each coordinate directly. */
static int reference(const uint32_t *v, unsigned n, uint32_t out[2])
{
    if (n < 1 || n > 31) return 1;
    uint32_t majority = 0, tie = 0;
    for (unsigned bit = 0; bit < 32; ++bit) {
        unsigned count = 0;
        for (unsigned i = 0; i < n; ++i) count += (v[i] >> bit) & 1u;
        if (count * 2u > n) majority |= UINT32_C(1) << bit;
        if (count * 2u == n) tie |= UINT32_C(1) << bit;
    }
    out[0] = majority; out[1] = tie;
    return 0;
}
static uint32_t rng_state = UINT32_C(0xcebba721);
static uint32_t rng(void)
{
    rng_state ^= rng_state << 13; rng_state ^= rng_state >> 17; rng_state ^= rng_state << 5;
    return rng_state;
}
static uint32_t pattern(unsigned n, unsigned c, unsigned i)
{
    switch (c) {
    case 0: return UINT32_MAX;
    case 1: return 0;
    case 2: return (i < n/2) ? UINT32_MAX : 0; /* maximal tie on even n */
    case 3: return (i < (n+1)/2) ? UINT32_MAX : 0;
    case 4: return (i & 1) ? UINT32_C(0xaaaaaaaa) : UINT32_C(0x55555555);
    default: return rng();
    }
}
void main(void)
{
    printk("HELIOS,1,START,transport=esp32s3_usb_serial_jtag,clock_hz=%u\n", (unsigned)sys_clock_hw_cycles_per_sec());
    replay_main();
    unsigned failures = (output[1] != 0 || output[9] != UINT32_C(0xfeedc0de));
    printk("HELIOS,1,REFERENCE_TEST,%s,checks=%u,hash=%08x\n", failures ? "FAIL" : "PASS", (unsigned)output[2], (unsigned)output[8]);
    printk("HELIOS,1,SCHEMA,n,case,round,reference_majority,reference_tie,bitplane_majority,bitplane_tie,ref_cycles,kernel_cycles,order\n");
    uint32_t hash = UINT32_C(2166136261);
    for (unsigned n = 1; n <= 31; ++n) {
        for (unsigned c = 0; c < CASES; ++c) {
            for (unsigned i = 0; i < n; ++i) votes[i] = pattern(n, c, i);
            reference(votes, n, scalar);
            if (bundle(votes, n, bitplane) || scalar[0] != bitplane[0] || scalar[1] != bitplane[1]) ++failures;
            /* Warm both routines on this exact vector; timing order alternates. */
            for (unsigned w=0; w<4; ++w) { reference(votes,n,scalar); bundle(votes,n,bitplane); }
            for (unsigned r = 0; r < ROUNDS; ++r) {
                uint32_t t0, t1, rc, kc;
                unsigned order = r & 1u;
                if (!order) {
                    t0=k_cycle_get_32(); reference(votes,n,scalar); t1=k_cycle_get_32(); rc=t1-t0;
                    t0=k_cycle_get_32(); bundle(votes,n,bitplane); t1=k_cycle_get_32(); kc=t1-t0;
                } else {
                    t0=k_cycle_get_32(); bundle(votes,n,bitplane); t1=k_cycle_get_32(); kc=t1-t0;
                    t0=k_cycle_get_32(); reference(votes,n,scalar); t1=k_cycle_get_32(); rc=t1-t0;
                }
                if (scalar[0] != bitplane[0] || scalar[1] != bitplane[1]) ++failures;
                hash = (hash ^ scalar[0]) * UINT32_C(16777619);
                hash = (hash ^ scalar[1]) * UINT32_C(16777619);
                sink ^= scalar[0] ^ scalar[1];
                printk("HELIOS,1,ROW,%u,%u,%u,%08x,%08x,%08x,%08x,%u,%u,%u\n", n,c,r,
                       scalar[0],scalar[1],bitplane[0],bitplane[1],rc,kc,order);
            }
        }
    }
    uint32_t invalid[2] = {UINT32_C(0x12345678),UINT32_C(0x87654321)};
    if (!bundle(votes,0,invalid) || invalid[0]!=UINT32_C(0x12345678) || invalid[1]!=UINT32_C(0x87654321)) ++failures;
    printk("HELIOS,1,RESULT,%s,failures=%u,hash=%08x,sink=%08x,rows=%u\n", failures?"FAIL":"PASS", failures,hash,sink,31u*CASES*ROUNDS);
    for (;;) k_sleep(K_SECONDS(1));
}
