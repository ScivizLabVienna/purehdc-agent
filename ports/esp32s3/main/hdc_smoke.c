#include "hdc_smoke.h"
#include <stddef.h>

_Static_assert(HDC_QUERIES == 32 && HDC_CANDIDATES == 32 && HDC_WORDS == 32,
               "Update the frozen fixture and expected receipt together.");
static uint32_t bank[HDC_CANDIDATES][HDC_WORDS];
static uint32_t queries[HDC_QUERIES][HDC_WORDS];
_Static_assert(sizeof bank + sizeof queries == 8192, "Fixture arena is 8 KiB.");

static uint32_t next_word(uint32_t *s)
{
    uint32_t x = *s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *s = x;
    return x;
}

void hdc_init(void)
{
    uint32_t seed = UINT32_C(0x9e3779b9);
    for (unsigned i = 0; i < HDC_CANDIDATES; ++i)
        for (unsigned w = 0; w < HDC_WORDS; ++w)
            bank[i][w] = next_word(&seed);
    for (unsigned q = 0; q < HDC_QUERIES; ++q)
        for (unsigned w = 0; w < HDC_WORDS; ++w)
            queries[q][w] = next_word(&seed);
    for (unsigned w = 0; w < HDC_WORDS; ++w) {
        bank[1][w] = bank[0][w];
        bank[2][w] = UINT32_MAX;
        bank[3][w] = UINT32_C(0x55555555);
        bank[4][w] = 0;
        bank[5][w] = UINT32_C(0xaaaaaaaa);
        queries[0][w] = bank[0][w];
        queries[1][w] = 0;
        queries[2][w] = UINT32_C(0xaaaaaaaa);
        queries[3][w] = 0;
    }
    queries[3][HDC_WORDS - 1] = UINT32_C(0x80000000);
}

static unsigned packed_distance(const uint32_t *a, const uint32_t *b)
{
    unsigned distance = 0;
    for (unsigned i = 0; i < HDC_WORDS; ++i) {
        uint32_t x = a[i] ^ b[i];
        x -= (x >> 1) & UINT32_C(0x55555555);
        x = (x & UINT32_C(0x33333333)) + ((x >> 2) & UINT32_C(0x33333333));
        x = (x + (x >> 4)) & UINT32_C(0x0f0f0f0f);
        x += x >> 8;
        x += x >> 16;
        distance += x & UINT32_C(0x3f);
    }
    return distance;
}

/* Same 16-word horizontal-reduction schedule as the assembly candidate. */
static unsigned grouped_distance(const uint32_t *a, const uint32_t *b)
{
    unsigned distance = 0;
    for (unsigned first = 0; first < HDC_WORDS; first += 16) {
        uint32_t lanes = 0;
        for (unsigned i = first; i < first + 16; ++i) {
            uint32_t x = a[i] ^ b[i];
            x -= (x >> 1) & UINT32_C(0x55555555);
            x = (x & UINT32_C(0x33333333)) + ((x >> 2) & UINT32_C(0x33333333));
            lanes += (x + (x >> 4)) & UINT32_C(0x0f0f0f0f);
        }
        for (unsigned shift = 0; shift < 32; shift += 8)
            distance += (lanes >> shift) & UINT32_C(0xff);
    }
    return distance;
}

#ifdef HDC_XTENSA_ASM
unsigned purehdc_s3_hamming1024(const uint32_t *, const uint32_t *);
#endif

/* Compare individual Boolean coordinates; no SWAR or popcount in the oracle. */
static unsigned oracle_distance(const uint32_t *a, const uint32_t *b)
{
    unsigned distance = 0;
    for (unsigned word = 0; word < HDC_WORDS; ++word)
        for (unsigned bit = 0; bit < 32; ++bit)
            distance += ((a[word] >> bit) & 1u) != ((b[word] >> bit) & 1u);
    return distance;
}

typedef unsigned (*distance_fn)(const uint32_t *, const uint32_t *);

static hdc_match scan(unsigned query, distance_fn distance_of)
{
    hdc_match m = { UINT16_MAX, UINT16_MAX };
    if (query >= HDC_QUERIES) return m;
    for (unsigned i = 0; i < HDC_CANDIDATES; ++i) {
        unsigned distance = distance_of(queries[query], bank[i]);
        if (distance < m.distance) {
            m.distance = (uint16_t)distance;
            m.index = (uint16_t)i;
        }
    }
    return m;
}

hdc_match hdc_search(unsigned query)
{
    return scan(query, packed_distance);
}

hdc_match hdc_search_grouped(unsigned query)
{
    return scan(query, grouped_distance);
}

#ifdef HDC_XTENSA_ASM
hdc_match hdc_search_s3(unsigned query)
{
    return scan(query, purehdc_s3_hamming1024);
}
#endif

int hdc_selftest(uint32_t *receipt)
{
    static const hdc_match sentinels[] = {{0,0}, {4,0}, {5,0}, {4,1}};
    uint32_t tag = UINT32_C(2166136261);
    if (receipt == NULL) return 1;
    *receipt = 0;
    if (hdc_search(HDC_QUERIES).index != UINT16_MAX) return 2;
    for (unsigned q = 0; q < HDC_QUERIES; ++q) {
        unsigned best = UINT16_MAX, best_id = UINT16_MAX;
        for (unsigned i = 0; i < HDC_CANDIDATES; ++i) {
            const unsigned ref = oracle_distance(queries[q], bank[i]);
            if (packed_distance(queries[q], bank[i]) != ref ||
                grouped_distance(queries[q], bank[i]) != ref) return 3;
#ifdef HDC_XTENSA_ASM
            if (purehdc_s3_hamming1024(queries[q], bank[i]) != ref) return 7;
#endif
            if (ref == best) best_id = i < best_id ? i : best_id;
            if (ref < best) { best = ref; best_id = i; }
            tag = (tag ^ (uint32_t)ref) * UINT32_C(16777619);
        }
        const hdc_match got = hdc_search(q);
        const hdc_match grouped = hdc_search_grouped(q);
        if (got.index != best_id || got.distance != best ||
            grouped.index != best_id || grouped.distance != best) return 4;
#ifdef HDC_XTENSA_ASM
        const hdc_match assembly = hdc_search_s3(q);
        if (assembly.index != best_id || assembly.distance != best) return 8;
#endif
        if (q < sizeof sentinels / sizeof sentinels[0] &&
            (got.index != sentinels[q].index || got.distance != sentinels[q].distance)) return 5;
        tag = (tag ^ (uint32_t)best_id) * UINT32_C(16777619);
    }
    if (tag != UINT32_C(0xffcc7911)) return 6;
    *receipt = tag;
    return 0;
}
