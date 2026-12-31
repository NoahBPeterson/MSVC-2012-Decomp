#include "tuple.h"
#include "p2dpc.h"


class TupleToHLSLCodeSegLocMap {
public:
    Tuple *curTuple;          // 0x0
    Tuple *otherTuple;        // 0x4
    int field_8;
    unsigned short field_c;
    void __thiscall EndTuple(Tuple *, unsigned, short);
    void __thiscall StartTuple(Tuple *, unsigned, short, unsigned, unsigned);
};

// @ 0x10237160 forced frame align pad
void __thiscall TupleToHLSLCodeSegLocMap::StartTuple(Tuple *t, unsigned a2, short a3, unsigned a4, unsigned a5)
{
    if (!t || !(t->flags & 1))
        return;
    Tuple *prev = curTuple;
    if (prev == t)
        return;
    if (prev != otherTuple) {
        unsigned line = t->line;
        __assume(line <= 0xffff); // Keep the widened load before the word test.
        if (!(unsigned short)line) {
            if (t->kind != 0x12)
                return;
            if (t->field_48 != 0x992)
                return;
        }
    }
    EndTuple(prev, a4, (short)a5);
    field_8 = a2;
    curTuple = t;
    field_c = (unsigned short)a3;
}
