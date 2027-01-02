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
        block->field_30 = MustOwnershipGenSet(block->bv);
        block->field_48 = MustOwnershipGenSet(block->field_38);
        block->field_4c = MustOwnershipGenSet(block->field_3c);
        block->field_34 = MustOwnershipGenSet(block->field_34);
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
            ReachingEdge *edge = (ReachingEdge *)block->incoming;
            if (edge) {
                SbvCopy(tmp, edge->target->field_4c);
                for (edge = edge->next; edge; edge = edge->next)
                    SbvAnd(tmp, edge->target->field_4c);
            }
            if (!SbvCmp(tmp, block->field_48)) {
                SbvCopy(block->field_48, tmp);
                SbvUnionMinus(block->field_4c, tmp, block->field_34, block->field_30);
                changed = 1;
            }
            block = block->next;
        }
    } while (changed == 1);
    SbvFree(tmp);
}
