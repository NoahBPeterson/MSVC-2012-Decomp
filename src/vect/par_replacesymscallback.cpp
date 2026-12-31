// Replaces a walked symbol by its promoted copy, through an equivalent symbol when it is part of a larger one.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBV;
struct tagSYMWALKDATA {
    tagSYM **slot;
};
unsigned char SbvTestBit(tagBV *, unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
// @ 0x101e8a20 exact
void PAR_ReplaceSymsCallback(tagSYMWALKDATA *walk)
{
    tagSYM **slot = walk->slot;
    tagSYM *sym = *slot;
    tagSYM *base = sym->base;
    unsigned long number = base->number;
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (SbvTestBit(state->promoted, number)) {
        tagSYM *replacement = base->replacement_40;
        if (base == sym)
            *slot = replacement;
        else
            *walk->slot = SymMakeEquiv(replacement, sym->type, sym->size_u, sym->offset);
    }
}
