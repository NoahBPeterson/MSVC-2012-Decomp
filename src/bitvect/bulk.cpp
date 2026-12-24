// build: /O2 /Oy-
#include "storage.h"

// Inlined SbvAlloc: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    if (node) {
        tls_450.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_450.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_450.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// A short input leaves a suffix of old nodes to return to the pool.
static __forceinline void releaseNode(tagBV *bv, tagSBV *node)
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
    if (tls_450.first[pool])
        tls_450.last[pool]->next = node;
    else
        tls_450.first[pool] = node;
    tls_450.last[pool] = node;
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
// @ 0x100d62c0 open 77% regalloc: pool base and end pointer lifetimes differ across getmem and the trailing unlink loop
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
        releaseNode(dst, p);
        p = next;
    }
}

// Merge sorted bases. Insert missing words before the current destination,
// then append all source words remaining when the destination runs out.
// @ 0x100d6470 open 87% regalloc: different registers for the insertion link and the three inlined node allocations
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
        }
        link = &p->next;
        p = *link;
    } while (p);
    while (s) {
        tagSBV *node = allocateNode(dst);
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
// @ 0x1016ba90 open 91% regalloc: the pool and TLS pointer spill to different slots, and the final word insertion moves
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
