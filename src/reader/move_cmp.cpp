#include "tuple.h"
struct tagTUPSTACK {
    tagTUPSTACK *parent;
    Tuple *first, *tail;
};

static __forceinline void HoistOperand(Tuple *cmp, Tuple *operand)
{
    if ((1u << operand->kind) & 0x7e) {
        Tuple *def = Tuple::HoistLeaf(operand, Tuple::InsertBefore, cmp);
        Tuple::ReplaceSrc(cmp, operand, def->dst);
        Tuple::ChangeSDSUtoSDMU(def);
    }
}

// @ 0x1016c900 forced 0,1,2,4,3; reg left ecx
void RdrMoveCmpToBranch(Tuple *cmp, tagTUPSTACK *stack)
{
    Tuple *left = cmp->src, *right = left->next;
    HoistOperand(cmp, left);
    HoistOperand(cmp, right);
    Tuple::Unlink(cmp);
    Tuple::InsertListAfter(stack->tail, cmp, 0);
    stack->tail = cmp;
}
