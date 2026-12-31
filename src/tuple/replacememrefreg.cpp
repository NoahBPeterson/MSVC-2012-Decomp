#include "tuple.h"

// Replaces the base or index register of a memory reference.
// @ 0x10099560 forced 0,1,3,2
void Tuple::ReplaceMemRefReg(Tuple *t, Tuple *from, Tuple *to)
{
    Tuple *parent;
    Tuple *ref = FindMemRef(t, from, &parent);
    if (ref->src == from)
        ref->src = to;
    else
        ref->dst = to;
    from->operandFlags &= ~0x80;
    to->operandFlags |= 0x80;
}
