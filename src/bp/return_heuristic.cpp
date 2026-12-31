#include "block.h"
#include "tuple.h"
#include "context.h"
struct tagARC {
    tagARC *next;
    int field_4[2];
    tagBLOCK *target;
};
unsigned char FbvTestBit(tagBV *, unsigned long);

static __forceinline Tuple *Follow(tagBLOCK *&block)
{
    int i = 0;
    do {
        tagARC *edge = block->successors;
        ++i;
        if (!edge || edge->next)
            break;
        block = edge->target;
    } while (i < 5);
    return block->last->prev;
}

// @ 0x100830f0 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,15,16,20,14,17,18,11,19; reg left edi; reg right edx; reg t263 edi; reg t260 esi
int BpReturnHeuristic(tagBLOCK *, tagBLOCK *left, tagBLOCK *right)
{
    Tuple *a = Follow(left);
    Tuple *b = Follow(right);
    int rightReturns = b->kind == 0x18 || b->kind == 0xf;
    int leftReturns = a->kind == 0x18 || a->kind == 0xf;
    if (rightReturns == leftReturns)
        return -1;
    if (!rightReturns) {
        unsigned long index = right->number_u;
        return FbvTestBit(tlsContext.postDoms[index], left->number_u) ? -1 : 0;
    }
    return FbvTestBit(tlsContext.postDoms[left->number_u], right->number_u) ? -1 : 1;
}
