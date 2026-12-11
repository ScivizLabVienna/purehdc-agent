#include "hdc_smoke.h"
#include <inttypes.h>
#include <stdio.h>
#include "esp_heap_caps.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

enum { SCANS = 256, BATCHES = 21 };
static int64_t us_sorted[BATCHES];
static volatile uint32_t receipt_sink;

static uint32_t run_batch(void)
{
    uint32_t hash = UINT32_C(2166136261);
    for (unsigned i = 0; i < SCANS; ++i) {
        const hdc_match m = hdc_search(i % HDC_QUERIES);
        hash = (hash ^ (((uint32_t)m.index << 16) | (uint32_t)m.distance))
               * UINT32_C(16777619);
    }
    receipt_sink = hash;
    return receipt_sink;
}

static void report_heap(const char *phase)
{
    const uint32_t caps = MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT;
    printf("MEM phase=%s free_bytes=%zu largest_block_bytes=%zu min_free_bytes=%zu\n",
           phase, heap_caps_get_free_size(caps), heap_caps_get_largest_free_block(caps),
           heap_caps_get_minimum_free_size(caps));
}

void app_main(void)
{
    uint32_t tag;
    /* Let a newly enumerated native USB console reconnect. */
    vTaskDelay(pdMS_TO_TICKS(2000));
    hdc_init();
    const int status = hdc_selftest(&tag);
    if (status != 0) {
        printf("HDC_FAIL code=%d\n", status);
        return;
    }
    printf("HDC_PASS pairs=1024 queries=32 fixture=%08" PRIx32 "\n", tag);
    printf("BUILD target=esp32s3 idf=%s configured_cpu_mhz=%d fixture_bytes=8192\n",
           esp_get_idf_version(), CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ);
    report_heap("before");
    if (run_batch() != UINT32_C(0x5ac1ca85)) {
        printf("BENCH_FAIL warmup\n");
        return;
    }

    for (unsigned i = 0; i < BATCHES; ++i) {
        const int64_t start = esp_timer_get_time();
        const uint32_t sum = run_batch();
        const int64_t elapsed = esp_timer_get_time() - start;
        if (sum != UINT32_C(0x5ac1ca85) || elapsed <= 0) {
            printf("BENCH_FAIL batch=%u receipt=%08" PRIx32 "\n", i, sum);
            return;
        }
        printf("BATCH i=%u scans=%u total_us=%" PRId64 " receipt=%08" PRIx32 "\n",
               i, (unsigned)SCANS, elapsed, sum);
        unsigned j = i;
        while (j > 0 && us_sorted[j - 1] > elapsed) {
            us_sorted[j] = us_sorted[j - 1];
            --j;
        }
        us_sorted[j] = elapsed;
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    /* p95 is nearest rank ceil(0.95 * 21), so zero-based index 19. */
    printf("BENCH_PASS batches=%u scans_per_batch=%u median_batch_us=%" PRId64
           " p95_batch_us=%" PRId64 " max_batch_us=%" PRId64 "\n",
           (unsigned)BATCHES, (unsigned)SCANS, us_sorted[10], us_sorted[19], us_sorted[20]);
    report_heap("after");
    fflush(stdout);
}
