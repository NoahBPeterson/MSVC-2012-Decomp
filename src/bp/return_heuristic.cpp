#include "tuple.h"
struct Edge {
    Edge *next;
    int field_4[2];
    tagBLOCK *target;
};
struct tagBLOCK {
    char field_0[12];
    Edge *successors;
    char field_10[16];
    Tuple *last;
    char field_24[0x94];
    unsigned long number;
};
extern __declspec(thread) tagBV **tls_b9c0;
unsigned char FbvTestBit(tagBV *, unsigned long);

static __forceinline Tuple *Follow(tagBLOCK *&block)
{
    int i = 0;
    do {
        Edge *edge = block->successors;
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
        unsigned long index = right->number;
        return FbvTestBit(tls_b9c0[index], left->number) ? -1 : 0;
    }
    return FbvTestBit(tls_b9c0[left->number], right->number) ? -1 : 1;
}
