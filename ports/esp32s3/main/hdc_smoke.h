#ifndef PUREHDC_SMOKE_H
#define PUREHDC_SMOKE_H
#include <stdint.h>
enum { HDC_WORDS = 32, HDC_CANDIDATES = 32, HDC_QUERIES = 32 };
typedef struct { uint16_t index, distance; } hdc_match;
void hdc_init(void);
hdc_match hdc_search(unsigned query);
hdc_match hdc_search_grouped(unsigned query);
#ifdef HDC_XTENSA_ASM
hdc_match hdc_search_s3(unsigned query);
#endif
int hdc_selftest(uint32_t *receipt);
#endif
