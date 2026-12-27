// build: /O2 /Oy-
#include "storage.h"
#include "context.h"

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
    if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = node;
    else
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node;
    (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
}

// @ 0x10057e60 forced 0,1,2,3,4,5,18,19,20,6,17,7,8,9,10,12,13,14,16,11,15; speed on; prio dst first; reg dst ebx; prio t268 last
void SbvMinus(tagBV *dst, tagBV *src)
{
    tagSBV *a = dst->head;
    tagSBV *b = src->head;
    while (a && b) {
        unsigned long right = b->firstBit;
        unsigned long left = a->firstBit;
        if (left < right) {
            a = a->next;
        } else if (left > right) {
            b = b->next;
        } else {
            a->bits &= ~b->bits;
            b = b->next;
            if (!a->bits) {
                tagSBV *node = a;
                a = a->next;
                releaseNode(dst, node);
            } else {
                a = a->next;
            }
        }
    }
}

// An exhausted source releases the entire remaining destination suffix.
static __forceinline void releaseSuffix(tagBV *bv, tagSBV *first)
{
    tagSBV *prev = bv->head;
    int pool = bv->pool;
    while (prev && prev->next != first)
        prev = prev->next;
    if (prev)
        prev->next = 0;
    else
        bv->head = 0;
    tagSBV *last = first;
    for (;;) {                                   // `while (last->next)` compiles to a loop with one more jump
        if (!last->next)
            break;
        last = last->next;
    }
    if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = first;
    else
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = first;
    (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = last;
}

static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[bv->pool])             // not `pool`: the list heads keep an index register of their own
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[bv->pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// @ 0x100d68b0 forced 0,1,2,3,4,24,10,11,12,13,5,8,9,6,7,30,31,32,33,34,35,25,41,42,43,26,27,51,29,14,15,16,17,18,19,21,46,23,36,47,48,49,37,54,38,52,40,53,20,44,45,22,50,28,39; counts entry=10000 fill @1=3 @2=2 @9=3 @10=1 @11=1 @12=99 @13=3 @14=2 @25=2 @26=3 @33=3 @34=1; reg _dst$1 edi; lines docs/forced/100d68b0.txt
void SbvAnd(tagBV *dst, tagBV *src)
{
    tagSBV *b = src->head;
    tagSBV *a = dst->head;
    if (!b) {
        ReturnList(dst);
        return;
    }
    while (a) {
        if (!b) {
            releaseSuffix(dst, a);
            return;
        }
        unsigned long right = b->firstBit;
        unsigned long left = a->firstBit;
        tagSBV *next;
        if (left == right) {
            a->bits &= b->bits;
            next = a->next;
            if (!a->bits)
                releaseNode(dst, a);
            b = b->next;
        } else if (left < right) {
            next = a->next;
            releaseNode(dst, a);
        } else {
            next = a;
            b = b->next;
        }
        a = next;
    }
}
