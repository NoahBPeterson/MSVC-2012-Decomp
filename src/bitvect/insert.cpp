#include "storage.h"
#include "context.h"

// Inlined SbvAlloc: a refill reserves ten nodes and returns the first. SbvGetOrAddNode has its own spelling below: its bytes
// need the refill in a helper of its own and `end` set after the store.
static __forceinline tagSBV *allocateNode(tagBV *bv)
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

// @ 0x100d6770 forced 0,1,6,8,9,7,2,3,4,5; frame align pad; reg pool ebx; reg prev edi; reg bv edx; reg node ecx; reg item edx; reg t263 esi; reg t274 eax; speed off
tagSBV *SbvAddNode(tagBV *bv, tagSBV *prev)
{
    tagSBV *node = allocateNode(bv);
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

// Reserves ten nodes for a pool, puts nine of them on its free list and returns the first.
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

// Optimize the standalone lookup for speed. SetBit inlines the
// same search under its own size policy.
#pragma optimize("t", on)
// @ 0x10055a30 forced 0,1,2,3,5,6,11,12,4~,7,8,9,10; frame align pad; reg _item$1 edx; reg t276 eax
__forceinline tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = (*(VectorPools *)tlsContext.firstFreeNode).first[bv->pool];
    if (node)
        (*(VectorPools *)tlsContext.firstFreeNode).first[bv->pool] = node->next;
    else
        node = refillPool(bv->pool);
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}
#pragma optimize("", on)

// @ 0x10055950 forced 0,1,2,13,3,7,4,5,6,8,9,10,11,12; counts entry=1000 fill; speed off; reg t337#2 ecx
void SbvSetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}
