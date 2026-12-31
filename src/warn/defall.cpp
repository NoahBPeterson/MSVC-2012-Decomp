#include "tuple.h"
struct tagBV;
void SbvSetAll(tagBV *bv, unsigned long count);
void SbvFreeList(tagBV *bv);

// A tuple that may define everything: all bits in `gen`, none in `kill`.
// @ 0x1016a5f0 exact
void WrnUninitGenKillDefAll(Tuple *t, tagBV *gen, tagBV *kill, unsigned long last)
{
    SbvSetAll(gen, last + 1);
    SbvFreeList(kill);
    t->cseState |= 8;
}
