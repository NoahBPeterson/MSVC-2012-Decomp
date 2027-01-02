// Comparing instructions, including the rename case.
#include "tuple.h"

struct InstrSym {
    int f0, f1, f2;
    void *ptr_c;
    int f10, f11;
    int field_18;
};

// Keeping the mask in a local and returning it by value makes the compiler emit
// the full-width `and eax, 6` here instead of narrowing the test to `test al, 6`.
static __forceinline int IsRegMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101e73a0 exact
int __fastcall Tuple::CmpInstrsRename(Tuple *a, Tuple *b)
{
    Tuple *d = a->dst;
    if (d && IsRegMask(d)) {
        InstrSym *s = (InstrSym *)d->field_24;
        if (s->field_18)
            return 0;
    }
    return Tuple::CmpInstrs(a, b);
}
