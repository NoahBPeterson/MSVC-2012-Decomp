#include "symbol.h"
struct tagBV;
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);


// @ 0x101a2dc0 exact
unsigned char GdfIsSymLive(tagSYM *sym, tagBV *live)
{
    if (!sym->field_18_p)
        return SbvTestBit(live, sym->bitIndex);
    return sym->live;
}

// @ 0x101aa510 exact
unsigned char GdfIsSymDead(tagSYM *sym, tagBV *dead)
{
    if (!sym->field_18_p)
        return SbvTestBit(dead, sym->bitIndex);
    return sym->dead;
}
