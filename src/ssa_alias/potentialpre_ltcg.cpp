// build: ltcg
// SsaPotentialPRE (ssa_alias). The whole-program link knows that Tuple::set_ssa_DefNo leaves ecx (the tuple) alone,
// so t1 stays in ecx over the call; the body below is the real set_ssa_DefNo (tupleGetSet/operands.cpp,
// 0x1008f5b0), which does the same.
#include "tuple.h"

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

// Keep the link from folding value == 0 into set_ssa_DefNo.
void set_ssa_DefNo_elsewhere(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

// @ 0x1008ee20 forced 0,2,5,3,4,6,8,9,1,7
void __fastcall SsaPotentialPRE(Tuple *t1, Tuple *t2)
{
    if (t2->field_24_byte) {
        t1->prev = 0;
        return;
    }
    for (Tuple *p = t2->src; p; p = p->next) {
        if (p->prev == t1) {
            t1->set_ssa_DefNo(0);
            t1->field_14 &= ~3;
            return;
        }
    }
    t1->field_14 &= ~3;
    t1->set_ssa_DefNo(0);
}
