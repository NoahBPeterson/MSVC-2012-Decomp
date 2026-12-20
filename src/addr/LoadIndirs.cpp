// Load the operands of an indirection into temporaries.
#include "tuple.h"

// @ 0x10064330 open 85% layout: profiled block order; original shares one second-operand test (jmp back) and puts the return first, the build duplicates the test after the first body
void __fastcall LoadIndirs(Tuple *t)
{
    if (t->src->kind == 6) {
        Tuple *old = t->src;
        Tuple *tmp = Tuple::MakeTmpUnary(0x13b, old->type, old, Tuple::InsertBefore, t);
        old = t->src;
        Tuple::ReplaceAndUnlinkSrc(t, old, tmp->dst);
        Tuple::Free(old);
    }
    unsigned char kind = t->src->next->kind;
    if (kind == 6) {
        Tuple *tmp = Tuple::MakeTmpUnary(0x13b, t->src->next->type, t->src->next, Tuple::InsertBefore, t);
        Tuple::ReplaceSrc(t, t->src->next, tmp->dst);
    }
}
