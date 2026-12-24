#include "tuple.h"
#include "accessors.h"

CHECKED_READ(intrinNum)
CHECKED_READ(sym)
CHECKED_READ(src)
CHECKED_READ(next)
CHECKED_READ(def)
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
int GSOptCheckOffsetAndScale(Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *);
int MdmGSOptCheckIntrinUseIsSafe(Tuple *);

// @ 0x101aee60 forced 0,1,2,3,4,18,19,22,23,24,5,6,13,14,15,16,17,11,12,7,8,9,10,26,20,21,25; speed off; counts entry=100000 v@1=0:1000,2:3000,4:2000,6:5000,8:500,22:300 fill; reg _first$1 edi; copyprop L21#2 off
int GSOptCheckIntrinUseIsSafe(Tuple *t, Tuple *use, tagSYM **base,
                            unsigned __int64 *offset, unsigned __int64 *scale)
{
    switch (Read_intrinNum(t)) {
    case 0xa7:
    case 0xa5:
    case 0xdb:
    case 0x34d:
    case 0x34f:
        return 1;
    case 0xa6:
    case 0xa4:
    case 0xac:
    case 0xad:
    case 0x34c:
    case 0x34e:
        break;
    default:
        return MdmGSOptCheckIntrinUseIsSafe(t);
    }
    Tuple *first = Read_src(t);
    int index = 1;
    for (Tuple *p = first; p; p = p->next) {
        if (p == use)
            break;
        ++index;
    }
    if (index != 1)
        return 1;
    // Read again here: the original copies the number to another register.
    unsigned short op = Read_intrinNum(t);
    if (op == 0xac || op == 0xad) {
        Tuple *third = Read_next(Read_next(first));
        return GSOptCheckOffsetAndScale(Read_src(Read_def(Read_sym(third))), base, offset, scale);
    }
    return 0;
}
