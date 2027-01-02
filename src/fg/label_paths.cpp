#include "tuple.h"

static __forceinline bool isBranch(Tuple *t)
{
    if (t->kind != 0x11 || t->field_3c)
        return false;
    unsigned op = t->opcode_u32;
    return op != 0x54d && (op <= 0x5bb || op == 0x627 || op >= 0x71d ||
        op == 0x63f || op == 0x6ae || op == 0x6af);
}

// @ 0x100b2ec0 forced 0,13,14,1,2,3,4,10,12,5,6,7,8,9/11; shrinkwrap off; reg t esi; speed off
void FgTransferLabelRefsNoRemove(Tuple *from, Tuple *to)
{
    for (;;) {
        Tuple *t = from->src;
        if (!t)
            return;
        t = (Tuple *)t->type.bits;
        if (!isBranch(t) || Tuple::HasBranchLabel(t))
            Tuple::ReplaceBranchTarget(t, to, 0);
        else
            Tuple::ReplaceJumpTableTarget(t, from, to);
    }
}
