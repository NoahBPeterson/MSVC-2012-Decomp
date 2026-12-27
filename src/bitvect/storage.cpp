#include "storage.h"
#include "context.h"

// FbvCreate inlines the free-list lookup, unlike the standalone call in take.cpp.
static __forceinline tagBV *TakeVector(tagMEMPOOL pool)
{
    tagBV *bv = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
    if (!bv)
        return (tagBV *)getmem(pool, sizeof(tagBV));
    (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = bv->nextFree;
    bv->head = 0;
    return bv;
}

static __forceinline void ReturnVector(tagBV *bv)
{
    int pool = bv->pool;
    bv->nextFree = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
    (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = bv;
}

// @ 0x100d71c0 exact
void BvFreePbv(tagBV *bv)
{
    ReturnVector(bv);
}

// @ 0x10070c50 forced 0,1,3,2; reg t179 edx; reg t178 ecx
tagBV *FbvCreate(tagMEMPOOL pool, unsigned long bits)
{
    tagBV *bv = TakeVector(pool);
    bv->bitCount = bits;
    bv->words = (BitWord *)getmem(pool, ((bits + 63) >> 6) * sizeof(BitWord));
    bv->pool = pool;
    return bv;
}

static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// @ 0x100d7150 forced 0,4,5,6,7,10,11,8,2,1,3,9; counts entry=10000 fill; reg pool edi; reg t188 ebx; reg t186 edx
void SbvFreeList(tagBV *bv)
{
    ReturnList(bv);
}

// @ 0x100d6b40 forced 0,1,2,3,5,6,7,8,9,10,11,12,13,4
void SbvFree(tagBV *bv)
{
    if (bv) {
        ReturnList(bv);
        ReturnVector(bv);
    }
}
