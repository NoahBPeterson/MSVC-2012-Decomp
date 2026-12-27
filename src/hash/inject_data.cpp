// Adds each pair's vector to the entries of every expression that its index touches (hash.obj).
#include <intrin.h>
#include "context.h"
#pragma intrinsic(_BitScanForward)

// Sparse vectors, as in src/bitvect/storage.h.
typedef unsigned __int64 BitWord;
char *getmem(unsigned pool, unsigned bytes);

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

struct tagPASBVPAIR {
    unsigned index;                 // 0x00
    tagBV *data;                    // 0x04
    tagPASBVPAIR *next;             // 0x08
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

void SbvOr(tagBV *dst, tagBV *src);
void SbvCopy(tagBV *dst, tagBV *src);
tagSBV *SbvAlloc(tagBV *bv);

extern const BitWord BIT_clear_masks[];

// SbvNextEx (bitvect.obj, bitvect/iterate.cpp) as the whole program's build sees it: it does not keep `pos`.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
}

// SbvNextEx for a vector that is already being read.
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long word, base, bit;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    if (_BitScanForward(&bit, word))
        bit += base;
    else
        bit = ~0UL;
    if (bit == ~0UL)
        return ~0UL;
    bit += pos->node->firstBit;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

// SbvAlloc, inlined: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvOr, inlined.
static __forceinline void Or(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = AllocateNode(dst);
                node->firstBit = base;
                node->next = p;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    for (; s; s = s->next) {
        tagSBV *node = SbvAlloc(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        link = &node->next;
    }
}

// @ 0x101399e0 forced 0,1,2,3,4,5,6,19,20,22,30,31,21,8,12,13,14,15,16,17,18,35,36,37,23,24,29,25,38,27,28,44,9,10,11,39,40,41,42,43,7,32,33,34,26; shrinkwrap off; speed off; reg _index$1 esi; reg _s$1 edi; prio _link$1 28; spill t539; spill t536; slot _link$1$9739 -8; slot _data$1$9732 -12; slot _pool$1$9745 -16; order 19 2 < 1; counts entry=18180 fill L2#1=99/900 @3=1 @4=99 L5#1=700/300 L8#1=600/9000 @19=100 @20=600 L9#1=9000/600
void HshInjectMassiveData(tagPASBVPAIR *pair)
{
    for (; pair; pair = pair->next) {
        unsigned index = pair->index;
        tagBV *data = pair->data;
        if (!tlsContext.tls_ebc8[index])
            continue;
        tagSBVNEXTPOS pos;
        for (unsigned long bit = SbvNextEx(tlsContext.tls_ebc8[index], &pos); bit != ~0UL; bit = NextBit(&pos)) {
            if (tlsContext.tls_e294[bit])
                SbvOr(tlsContext.tls_e294[bit], data);
            Or(tlsContext.aliasSets[bit], data);
        }
    }
}
