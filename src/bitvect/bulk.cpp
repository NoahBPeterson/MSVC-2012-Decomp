// build: /O2 /Oy-
#include "storage.h"
#include "context.h"

// Inlined SbvAlloc: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).first[pool];
    CContext *state = &tlsContext;
    if (node) {
        state->firstFreeNode[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        state->firstFreeNode[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        state->lastFreeNode[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// A short input leaves a suffix of old nodes to return to the pool.
__forceinline void SbvFreeNode(tagBV *bv, tagSBV *node)
{
    int pool = bv->pool;
    tagSBV *prev = bv->head;
    while (prev && prev->next != node)
        prev = prev->next;
    if (prev)
        prev->next = node->next;
    else
        bv->head = node->next;
    node->next = 0;
    if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = node;
    else
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node;
    (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
}

static __forceinline tagSBV *insertAfter(tagBV *bv, tagSBV *prev, tagSBV *node)
{
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

// Reuse the old nodes before growing the result.
// @ 0x100d62c0 forced frame align pad; counts entry=10000 fill @3=0 @4=1 @17=3 @18=1 @19=99 @20=1; order 4 9 < 7; prio _state$1 14; lines docs/forced/100d62c0.txt
__forceinline void SbvCopy(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = insertAfter(dst, prev, allocateNode(dst));
        }
        prev->firstBit = s->firstBit;
        prev->bits = s->bits;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        SbvFreeNode(dst, p);
        p = next;
    }
}

// Inlined SbvAlloc of the last loop: it reaches the free lists through the thread block itself, so its refill is a
// helper of its own (the spelling of SbvGetOrAddNode in insert.cpp).
static __forceinline tagSBV *refillPool(int pool)
{
    tagSBV *node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
    tagSBV *item = node + 1;
    (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = item;
    tagSBV *end = node + 9;
    while (item < end) {
        item->next = item + 1;
        ++item;
    }
    (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = end;
    end->next = 0;
    return node;
}

static __forceinline tagSBV *appendNode(tagBV *bv)
{
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).first[bv->pool];
    if (node)
        (*(VectorPools *)tlsContext.firstFreeNode).first[bv->pool] = node->next;
    else
        node = refillPool(bv->pool);
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// Merge sorted bases. Insert missing words before the current destination,
// then append all source words remaining when the destination runs out.
// @ 0x100d6470 forced 0,1,2,20,21,22,23,24,3,26,27,28,4,5,6,7,8,9,10,11,12,13,14,25,29,33,30,31,32~,15,16,17,18,19,34,35,36,37,38,39,40,41,42/43,44,45; inline ?SbvFreeNode@@YIXPAUtagBV@@PAUtagSBV@@@Z no; counts entry=100000 fill @1=9 @2=1 @9=1 @10=99 @13=1 @14=9 @17=9 @18=1 @25=9 @26=1 @29=9 @30=1; reg _base$1 ebx; prio _base$1 first; prio _dst$1 last; prio _state$1#1 24; prio _state$1#2 40; reg _node$1#1 ecx; reg __tls_array$2#2 edx; reg _link$1#2 eax; order 6 10 < 8; order 10 4 < 3 < 1; order 10 6 < 7 < 2; lines docs/forced/100d6470.txt
void SbvOr(tagBV *dst, tagBV *src)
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
        unsigned long current = p->firstBit;
        if (current >= base) {
            if (current > base) {
                tagSBV *node = allocateNode(dst);
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
            link = &p->next;
            p = *link;
        } else {
            // Both cases step on for themselves. c2 merges the two tails late; with a single one after the `if` it
            // stores the first link from another register and gives the variables other stack slots.
            link = &p->next;
            p = *link;
        }
    } while (p);
    while (s) {
        tagSBV *node = appendNode(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

tagSBV *SbvAlloc(tagBV *);

// The final word uses the size-optimized loop and its short epilogue.
#pragma optimize("s", on)
// Even an exactly full final word goes through the per-bit loop.
// @ 0x1016ba90 forced 0,16,17,18,20,21,22,23,24,1,2,3,4,10,11,13,14,15,5,6,7,8,9,19,12; reg words eax; frame align pad
void SbvSetAll(tagBV *bv, unsigned long count)
{
    tagSBV *node = bv->head;
    unsigned long words = (count + 63) >> 6;
    tagSBV *prev = 0;
    unsigned long first = 0;
    if (words > 1) {
        --words;
        do {
            if (!node)
                node = insertAfter(bv, prev, allocateNode(bv));
            node->bits = ~BitWord(0);
            node->firstBit = first;
            first += 64;
            prev = node;
            node = node->next;
        } while (--words);
    }
    if (first < count) {
        if (!node)
            node = insertAfter(bv, prev, SbvAlloc(bv));
        node->firstBit = first;
        do {
            node->bits |= BIT_masks[first & 63];
        } while (++first < count);
    }
}
#pragma optimize("", on)
