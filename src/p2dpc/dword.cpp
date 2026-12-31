#include "tuple.h"

class DPCCodeEmitter {
protected:
    static int UseDwordType(TupleType t);
};

// @ 0x10237930 forced reg _low$1 ecx; reg _result$1 edx
int DPCCodeEmitter::UseDwordType(TupleType t)
{
    int result;
    unsigned base = t.BaseType();
    if (base == 6 || base == 7) {
        result = 0;
    } else {
        unsigned short low = (unsigned short)(t.bits & 0xfff);
        unsigned short one = 1;
        result = 1;
        if (low != 4 && low != 0 && low != one &&
            t.bits != 0x3004 && t.bits != 0x3008 && t.bits != 0x1008 && t.bits != 0x2008)
            result = 0;
    }
    return result;
}
