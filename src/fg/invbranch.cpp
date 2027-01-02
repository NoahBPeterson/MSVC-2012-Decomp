// Inverting a branch.
#include "tuple.h"

extern const unsigned char TupCCInverse[32];

// @ 0x101c1f80 forced 0,2,1,3,4,5,6,7,8,9,10,11
Tuple *__fastcall FgIsInvBranch(Tuple *a, Tuple *b)
{
    Tuple *s = a->prev;
    unsigned char k = s->kind;
    while (k == KIND_LABEL) {
        s = s->prev;
        k = s->kind;
    }
    if (k != 0x11 || !s->field_3c)
        return nullptr;
    if ((s->condition & 0x1f) != TupCCInverse[b->condition & 0x1f])
        return nullptr;
    if (!Tuple::HasBranchLabel(s))
        return nullptr;
    Tuple *x = s->src;
    x = *(Tuple **)((char *)x + 0x24);
    x = *(Tuple **)((char *)x + 0x37);
    do {
        x = *(Tuple **)((char *)x + 0x18);
    } while (x->kind == KIND_LABEL);
    return (x == b) ? s : nullptr;
}
