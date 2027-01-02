#include "sym.h"

int PpSsaIndir1Compatible2(Tuple *, Tuple *);

static __forceinline int IndirectStart(Tuple *t)
{
    return t->field_38 + (t->indirectSym ? t->indirectSym->offset : 0);
}

static __forceinline int IndirectSize(Tuple *t)
{
    // Read the size from the low halfword of the tuple type.
    return static_cast<unsigned short>(t->type.bits) & 0xfff;
}

// @ 0x1019ab30 forced 0,11,12,1,3,4,6,7,8,9,10,2,5
int PpSsaIndir1Overlaps2(Tuple *a, Tuple *b)
{
    if (!PpSsaIndir1Compatible2(a, b))
        return 1;
    int astart = IndirectStart(a);
    int bstart = IndirectStart(b);
    if (astart >= bstart) {
        if (bstart + IndirectSize(b) <= astart)
            return 0;
    } else if (astart + IndirectSize(a) <= bstart) {
        return 0;
    }
    return 1;
}
