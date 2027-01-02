// Indirect-reference containment query used by the late SSA peepholes.
#include "ssa.h"

int __fastcall PpSsaIndir1Compatible2(Tuple *, Tuple *);

struct IndirOffset {
    char pad_0[0x28];
    int offset;
};

// @ 0x100722f0 forced 0,3,10,5,7,11,9,2,8,1,4,6; counts entry=1000 fill; speed off
int __fastcall PpSsaIndir1Covers2(Tuple *a, Tuple *b)
{
    if (!PpSsaIndir1Compatible2(a, b))
        return 0;
    int aoff = a->field_2c ? ((IndirOffset *)a->field_2c)->offset : 0;
    int astart = a->field_38 + aoff;
    int boff = b->field_2c ? ((IndirOffset *)b->field_2c)->offset : 0;
    int bstart = b->field_38 + boff;
    if (astart > bstart)
        return 0;
    int asize = a->type.Size();
    int bsize = b->type.Size();
    return astart + asize >= bstart + bsize;
}
