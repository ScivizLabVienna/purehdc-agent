#include "hdc_smoke.h"
#include <inttypes.h>
#include <stdio.h>
int main(void)
{
    uint32_t tag;
    hdc_init();
    const int status = hdc_selftest(&tag);
    if (status != 0) {
        fprintf(stderr, "HDC_FAIL code=%d\n", status);
        return status;
    }
    printf("HDC_PASS pairs=1024 queries=32 fixture=%08" PRIx32 "\n", tag);
    return 0;
}
