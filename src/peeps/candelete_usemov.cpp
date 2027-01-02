// PpCanDeleteUseMov (peeps.obj): may the definition moves from t up to the use u be deleted? They may when no
// instruction between them writes something that interferes with u's destination; a destination that is a register
// (kind 1) naming a symbol of class 1 can never be written, and one of a register or a leaf (kinds 1 and 2) whose
// symbol is not of class 3 needs the moves to be of the low 12 bits of u's type.
#include "symbol.h"
#include "tuple.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int regKindMask(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10081420 forced 0,1,2,5,6,7,8,19,20,9,10,11,12,13,14,15,16,17,18,22,23,24,3,4,21
int __fastcall PpCanDeleteUseMov(Tuple *t, Tuple *u)
{
    Tuple *d = u->dst;
    // The kind is read through u->dst here: so the compiler compares it in memory and loads it again for the mask
    // below, as the original does; through d it would keep the one load.
    if (u->dst->kind == KIND_REG && d->reg && d->reg->kind == 1 && d->sym->kind == 1)
        return 0;
    if (!(regKindMask(d) && d->sym->kind == 3) && (((unsigned short)t->type ^ (unsigned short)u->type) & 0xfff))
        return 0;
    for (;; t = t->next) {
        if (t == u)
            return 1;
        if (!(t->flags & TUPLE_IS_INSTR))
            return 0;
        for (Tuple *s = t->src; s; s = s->next)
            if (ItfPartialInterf(d, s))
                return 0;
        for (Tuple *s = t->dst; s; s = s->next)
            if (ItfPartialInterf(d, s))
                return 0;
    }
}
