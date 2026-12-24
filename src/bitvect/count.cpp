#include "storage.h"

// Each step sums into the shifted half, so the two names take turns.
static __forceinline unsigned countHalf(unsigned x)
{
    unsigned y = (x >> 1) & 0x55555555;
    y += x & 0x55555555;
    x = (y >> 2) & 0x33333333;
    x += y & 0x33333333;
    y = (x >> 4) & 0x0f0f0f0f;
    y += x & 0x0f0f0f0f;
    x = (y >> 8) & 0x00ff00ff;
    x += y & 0x00ff00ff;
    return (x >> 16) + (x & 0xffff);
}

static __forceinline unsigned countWord(BitWord bits)
{
    unsigned low = (unsigned)bits;
    unsigned high = (unsigned)(bits >> 32);
    unsigned n = countHalf(low);
    __assume(n <= 32);
    return n + countHalf(high);
}

// @ 0x10180ea0 forced reg t241 ecx; reg t240 ecx
unsigned long SbvCount(tagBV *bv)
{
    unsigned long count = 0;
    for (tagSBV *node = bv->head; node; node = node->next) {
        BitWord bits = node->bits;
        count += countWord(bits);
    }
    return count;
}

// @ 0x10179f80 forced reg t245 ecx; reg t244 ecx
unsigned long FbvCount(tagBV *bv)
{
    unsigned long count = 0;
    unsigned n = (bv->bitCount + 63) >> 6;
    BitWord *word = bv->words;
    for (; n; --n)
        count += countWord(*word++);
    return count;
}
