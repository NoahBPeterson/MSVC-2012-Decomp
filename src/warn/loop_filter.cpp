// build: ltcg
#include "analysis_types.h"
#include "context.h"

// Sparse vector and free lists used by SbvFreeList (bitvect/storage.h).
struct tagSBV {
    unsigned long firstBit;
    unsigned bits[2];
    tagSBV *next;
};
struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};
struct VectorPools {
    tagSBV *first[47], *last[47];
};
struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
};
struct tagNATURALLOOP {
    char field_0[8];
    tagNATURALLOOP *next;
    LoopBlock *blocks;
};
int WrnGetLoopMayNotIter(tagNATURALLOOP *);
void WrnPropagateOneLoop(tagNATURALLOOP *, int);
void BvFreePbv(tagBV *);

// As in bitvect/storage.cpp, the linked list release preserves ecx for BvFreePbv.
__declspec(noinline) void SbvFreeList(tagBV *bv)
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

static __forceinline void release(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        BvFreePbv(bv);
    }
}

// @ 0x10105730 forced 0,1,2,3,14,4,5,11,6,8,10,7,9,12,13
void PropagateLoopFilter(tagFUNC *func)
{
    for (tagNATURALLOOP *loop = func->loops; loop; loop = loop->next)
        WrnPropagateOneLoop(loop, !WrnGetLoopMayNotIter(loop));
    for (tagNATURALLOOP *loop = func->loops; loop; loop = loop->next) {
        for (LoopBlock *item = loop->blocks; item; item = item->next) {
            tagBLOCK *block = item->block;
            release(block->field_38);
            release(block->field_3c);
            block->field_38 = 0;
            block->field_3c = 0;
        }
    }
}
