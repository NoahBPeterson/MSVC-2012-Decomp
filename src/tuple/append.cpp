// Helpers that append operands.
#include "tuple.h"

struct InstrSym {
    int f0, f1, f2;
    void *ptr_c;
    int f10, f11;
    Tuple *def;
};

extern void __fastcall SymSetSyDef(tagSYM *, Tuple *);

// @ 0x101e7320 forced frame align pad
void __fastcall Tuple::AppendTmpregDst(Tuple *t, Tuple *sym)
{
    Tuple::AppendDst(t, sym);
    InstrSym *s = (InstrSym *)sym->field_24;
    if (!*(int *)((char *)s->ptr_c + 0x10))
        s->def = t;
    else
        SymSetSyDef((tagSYM *)s, t);
}
