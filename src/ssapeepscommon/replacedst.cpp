#include "symbol.h"
#include "tuple.h"

void SymSetSyDef(tagSYM *, Tuple *);

// @ 0x10186410 forced 0,1,2,3,7/4,5,6; frame align pad
void PpSsaTupReplaceDst(Tuple *t, Tuple *dst)
{
    if (dst->operandFlags & 0x40)
        Tuple::UnlinkDst(dst->prev, dst);
    Tuple::ReplaceDst(t, t->dst, dst);
    dst->prev = t;
    unsigned mask = (1u << dst->kind) & 6;
    __assume(mask <= 6); // Keep the full-width and before branching.
    if (mask) {
        tagSYM *sym = dst->sym;
        if (sym->definition) {
            if (!sym->base->next)
                sym->definition = t;
            else
                SymSetSyDef(sym, t);
        }
    }
}
