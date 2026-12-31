#include "symbol.h"
struct tagBV;
unsigned char SbvTestAndClrBit(tagBV *bv, unsigned long bit);

// Removes every symbol inside the storage of this one from a set. 1 when one was there.
// @ 0x101808f0 exact
int PtInlClrOverlappedSyms(tagSYM *sym, tagBV *symbols)
{
    int cleared = 0;
    for (tagSYM *s = sym->base; s; s = s->next)
        if (sym->offset <= s->offset && sym->offset + sym->size >= s->offset + s->size)
            cleared |= SbvTestAndClrBit(symbols, s->number);
    return cleared;
}
