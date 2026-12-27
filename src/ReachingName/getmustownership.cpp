// build: ltcg
// ReachingNameAnalyzer::GetMustOwnership (ReachingName.obj): linked with SbvFreeList so LTCG keeps ecx across the call.
#include "fleet/reachingname_s070.h"
#include "context.h"

struct tagSBV {
    char pad_0[0xc];
    tagSBV *next;
};
struct tagBVList {
    tagSBV *head;
    signed char pool;
};
struct SbvFreePools {
    tagSBV *first[47];
    tagSBV *last[47];
};

// Real SbvFreeList body (src/bitvect/storage.cpp): leaves ecx untouched across the call.
__declspec(noinline) void SbvFreeList(tagBV *bvArg)
{
    tagBVList *bv = (tagBVList *)bvArg;
    if (bv->head) {
        int pool = bv->pool;
        if ((*(SbvFreePools *)tlsContext.firstFreeNode).first[pool])
            (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(SbvFreePools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// @ 0x101e16c0 forced frame align pad
void ReachingName::ReachingNameAnalyzer::GetMustOwnership()
{
    tagBLOCK *block = field_24->blocks->head;
    while (block) {
        block->bv_30 = MustOwnershipGenSet(block->bv_2c);
        block->bv_48 = MustOwnershipGenSet(block->bv_38);
        block->bv_4c = MustOwnershipGenSet(block->bv_3c);
        block->bv_34 = MustOwnershipGenSet(block->bv_34);
        block = block->next;
    }
    tagBV *tmp = BvAllocPbv((tagMEMPOOL)9);
    tmp->pool_kind = 9;
    int changed;
    do {
        tagFUNC *func = field_24;
        changed = 0;
        block = func->blocks->head;
        while (block) {
            SbvFreeList(tmp);
            ReachingEdge *edge = block->field_8;
            if (edge) {
                SbvCopy(tmp, edge->target->bv_4c);
                for (edge = edge->next; edge; edge = edge->next)
                    SbvAnd(tmp, edge->target->bv_4c);
            }
            if (!SbvCmp(tmp, block->bv_48)) {
                SbvCopy(block->bv_48, tmp);
                SbvUnionMinus(block->bv_4c, tmp, block->bv_34, block->bv_30);
                changed = 1;
            }
            block = block->next;
        }
    } while (changed == 1);
    SbvFree(tmp);
}
