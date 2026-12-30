#include "bitvector.h"
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

enum tagMEMPOOL : int;



tagBV *BvAllocPbv(tagMEMPOOL pool);
tagBV *FbvCreate(tagMEMPOOL pool, unsigned long bits);
void SbvCopy(tagBV *dst, tagBV *src);

// @ 0x10126700 exact
tagBV *SbvCreate(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

// @ 0x100d43a0 exact
tagBV *SbvCreateFrom(tagBV *src)
{
    tagBV *copy = SbvCreate((tagMEMPOOL)src->pool);
    SbvCopy(copy, src);
    return copy;
}

// @ 0x101b0850 exact
unsigned long SbvChunkCount(tagBV *bv)
{
    unsigned long count = 0;
    for (tagSBV *node = bv->head; node; node = node->next)
        ++count;
    return count;
}

// @ 0x100d3950 forced 0,3,4,1,2,5,6,7
tagSBV *SbvGetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first)
            return node->firstBit == first ? node : 0;
    return 0;
}

// @ 0x10070ba0 exact
void FbvSetBit(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] |= BIT_masks[bit & 63];
}

// @ 0x10137f20 exact
void FbvClrBit(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] &= BIT_clear_masks[bit & 63];
}

// @ 0x10073080 exact
unsigned char FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}

// @ 0x10137970 exact
unsigned char FbvIsEmpty(tagBV *bv)
{
    unsigned count = (bv->bitCount + 63) >> 6;
    BitWord *word = bv->words;
    for (unsigned i = 0; i < count; ++i, ++word)
        if (*word)
            return 0;
    return 1;
}

// @ 0x100860e0 exact
void FbvAnd(tagBV *dst, tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out &= *in;
        ++out;
        ++in;
    } while (--count);
}

// @ 0x10070bd0 exact
void FbvOr(tagBV *dst, tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out |= *in;
        ++out;
        ++in;
    } while (--count);
}

// @ 0x1006f6e0 exact
void FbvCopy(tagBV *dst, tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out++ = *in++;
    } while (--count);
}

// @ 0x100c9670 exact
void FbvMinus(tagBV *dst, tagBV *src)
{
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *out = dst->words;
    BitWord *in = src->words;
    while (count--) {
        *out &= ~*in;
        ++out;
        ++in;
    }
}

// @ 0x100c9640 exact
void FbvUnionMinus(tagBV *dst, tagBV *src, tagBV *remove, tagBV *add)
{
    FbvCopy(dst, src);
    FbvMinus(dst, remove);
    FbvOr(dst, add);
}

// @ 0x1016beb0 forced frame align pad
tagBV *FbvCreateFrom(tagBV *src)
{
    tagBV *copy = FbvCreate((tagMEMPOOL)src->pool, src->bitCount);
    FbvOr(copy, src);
    return copy;
}
