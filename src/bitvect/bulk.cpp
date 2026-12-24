// build: /O2 /Oy-
#include "storage.h"

// The thread's state from offset 8 on, with the same free lists: a refill reaches them through one pointer to it.
struct ThreadState {
    char field_8[0x448];
    tagSBV *first[47];
    tagSBV *last[47];
};
extern __declspec(thread) ThreadState tls_8;

// Inlined SbvAlloc: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    ThreadState *state = &tls_8;
    if (node) {
        state->first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        state->first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        state->last[pool] = end;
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

// Merge sorted bases. Insert missing words before the current destination,
// then append all source words remaining when the destination runs out.
// @ 0x100d6470 open 88% regalloc: with registers forced only cold parts still differ. With SbvFreeNode kept a call in the inlined SbvCopy (inline ...=no), counts entry=1000 fill L14#1=9/1 L15#1=1/9 L27#1=9/1, base first in ebx, dst last in ebx, link ebx, and SbvCopy's s first in esi, prev first in edi, p last in ecx (its variables need names of their own for that), both loops, the copy and the insertion come out nearly as in the original. Left: the registers of the three refills, the last loop's refill (it computes base + pool * 4 once, for first and last) and the block order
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
