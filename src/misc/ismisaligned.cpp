// Returns whether a memory tuple has less alignment than required.
#include "tuple.h"

struct SymAlign {
    char pad_00[0x30];
    unsigned char align; // 0x30
};

// @ 0x10171b90 forced 0,2,1,3,6,7,4,5,8,9,10,11,12,13,14
int __fastcall MscIsMisAligned(Tuple *t, int align)
{
    if (!t)
        return 0;
    if (align < 0x10)
        return 0;
    unsigned int curAlign = 1;
    if (t->kind == 6) {
        unsigned int a = t->field_3c_u8;
        if (a >= curAlign)
            curAlign = a;
    } else if (t->kind == 2) {
        curAlign = ((SymAlign *)t->sym)->align;
    } else {
        return 0;
    }
    unsigned int req = 0;
    unsigned int tmp = (unsigned int)align;
    while (tmp >>= 1)
        req++;
    req++;
    // Only the low byte of the required alignment is compared, as in the original.
    return curAlign < (unsigned int)(unsigned char)req;
}
