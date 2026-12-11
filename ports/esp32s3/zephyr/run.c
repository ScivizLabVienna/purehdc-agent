#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "hdc_smoke.h"

/* Identical warmed queries. Each of the six method orders is used four times. */
enum { SCANS = 256, ROUNDS = 24 };
typedef hdc_match (*search_fn)(unsigned);
static const search_fn runs[] = {hdc_search, hdc_search_grouped, hdc_search_s3};
static const char *const names[] = {"c_word", "c_group", "assembly"};
static const unsigned char orders[6][3] = {
    {0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}
};
static volatile uint32_t sink;

static uint32_t run_batch(search_fn search)
{
    uint32_t tag = UINT32_C(2166136261);
    for (unsigned i = 0; i < SCANS; ++i) {
        const hdc_match got = search(i % HDC_QUERIES);
        const uint32_t receipt = ((uint32_t)got.index << 16) | got.distance;
        tag = (tag ^ receipt) * UINT32_C(16777619);
    }
    sink = tag;
    return sink;
}

int main(void)
{
    uint32_t receipt = 0;
    k_msleep(2000);
    hdc_init();
    const int status = hdc_selftest(&receipt);
    if (status != 0) {
        printk("HDC_FAIL code=%d\n", status);
        return status;
    }
    printk("HDC_PASS pairs=1024 queries=32 fixture=%08x arms=3\n", (unsigned)receipt);
    for (unsigned method = 0; method < 3; ++method)
        if (run_batch(runs[method]) != UINT32_C(0x5ac1ca85)) {
            printk("BENCH_FAIL warmup method=%s\n", names[method]);
            return 1;
        }
    for (unsigned round = 0; round < ROUNDS; ++round) {
        uint32_t elapsed[3];
        for (unsigned slot = 0; slot < 3; ++slot) {
            const unsigned method = orders[round % 6][slot];
            const uint32_t start = k_cycle_get_32();
            const uint32_t tag = run_batch(runs[method]);
            elapsed[slot] = k_cycle_get_32() - start;
            if (tag != UINT32_C(0x5ac1ca85) || elapsed[slot] == 0) {
                printk("BENCH_FAIL round=%u method=%s\n", round, names[method]);
                return 1;
            }
        }
        for (unsigned slot = 0; slot < 3; ++slot) {
            const unsigned method = orders[round % 6][slot];
            printk("BATCH round=%u slot=%u method=%s scans=%u cycles=%u receipt=5ac1ca85\n",
                   round, slot, names[method], (unsigned)SCANS, (unsigned)elapsed[slot]);
        }
        k_msleep(20);
    }
    printk("BENCH_PASS rounds=%u methods=3 timer_hz=%u\n",
           (unsigned)ROUNDS, (unsigned)sys_clock_hw_cycles_per_sec());
    return 0;
}
