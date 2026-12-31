// Kill assignments whose live ranges overlap the given symbol, in its scope tree.
#include "symbol.h"
#include "context.h"
struct tagBV;
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);


// @ 0x101a6420 forced 0,1,2,3,10,4/5,6,7,8,9; frame align on
void __fastcall GoptKillAssigns(tagSYM *sym, tagSYM *arg)
{
    tagBV *bv = sym->assignments;
    if (bv) {
        SbvMinus(tlsContext.available, bv);
        if (tlsContext.killed)
            SbvOr(tlsContext.killed, bv);
    }
    tagSYM *child = sym->base;
    if (child == arg)
        return;
    for (tagSYM *s = child; s; s = s->next) {
        if (s == sym)
            continue;
        if (s->offset >= sym->size + sym->offset)
            continue;
        if (sym->offset >= s->size + s->offset)
            continue;
        GoptKillAssigns(s, child);
    }
}
