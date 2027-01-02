// Testing whether a type is equivalent to a small managed base type.
#include "tuple.h"
#include "symbol.h"

#pragma pack(push, 1)
struct Sym {
    TupleType type;
    Sym *next;
    char pad[0x14];
    unsigned field_1c;
    char pad2[0x1b];
    unsigned flags_3b;
};
#pragma pack(pop)

// @ 0x101f4280 exact
unsigned char __fastcall WvmTypeIsSmallMbEquivBase(TupleType type, tagSYM *sym)
{
    Sym *p = (Sym *)sym->base_p;
    Sym *inner = p->next;
    if ((type.BaseType() != 6 && type.BaseType() != 7) ||
        p->type.BaseType() == 6 || p->type.BaseType() == 7)
        return 0;
    if (inner && (inner->flags_3b & 0x1f) == 6) {
        volatile unsigned *slot = (volatile unsigned *)&type;
        if ((*slot & 0xfff) == inner->field_1c || !(type.bits & 0xfff))
            return 1;
    }
    return 0;
}
