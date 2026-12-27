// Killing the expressions that depend on a symbol.
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagBV;
void SbvMinus(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);

struct tagSYM {
    char field_0[0xc];
    tagSYM *base, *next;
    char field_14[0x10];
    int size, offset;
    char field_2c[0x1c];
    tagBV *expressions;
    int field_4c;
    unsigned generation;
};

// @ 0x10055e90 forced 0,1,2,3,4,5,6,7,11,12/8,9,10; frame align on
void GoptKillExpr(tagSYM *sym, tagSYM *parent)
{
    if (sym->generation == tlsContext.generation)
        return;
    if (sym->expressions) {
        SbvMinus(tlsContext.available, sym->expressions);
        if (tlsContext.killed)
            SbvOr(tlsContext.killed, sym->expressions);
        sym->generation = tlsContext.generation;
    }
    _ReadWriteBarrier(); // Finish the generation update before loading the alias chain.
    tagSYM *base = sym->base;
    if (base == parent)
        return;
    for (tagSYM *s = base; s; s = s->next) {
        if (s == sym)
            continue;
        if (s->offset >= sym->size + sym->offset)
            continue;
        if (sym->offset >= s->size + s->offset)
            continue;
        GoptKillExpr(s, base);
    }
}
