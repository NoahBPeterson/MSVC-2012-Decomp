// Intrinsic recognition used by the uninitialised-variable warnings.
#include "fleet/warn_s075.h"

extern TupleType g_103f9834;                       // the empty-class type

static __forceinline int Base(unsigned long bits) { return (bits >> 12) & 0x1f; }
// @ 0x101eca20 exact
int __fastcall WrnIsEmptyClass(tagSYM *sym, TupleType type)
{
    if (sym->classType == sym
        && (TupleType::EquivType(type, g_103f9834)
            || ((Base(type.bits) == 6 || Base(type.bits) == 7) && (unsigned short)(type.bits & 0xfff) == 1)))
        return 1;
    return 0;
}

// @ 0x101eca70 exact
int __fastcall WrnIsMMIntrinProvidesDefOfArg(Tuple *t, Tuple *arg)
{
    if (t->kind != 0x12)
        return 0;
    switch (t->field_48) {
    case 0x1e8:
    case 0x1e9:
    case 0x257:
    case 0x295:
    case 0x296:
    case 0x297:
        return arg == t->src;
    default:
        return 0;
    }
}

// @ 0x101ecab0 exact
int __fastcall WrnIsPackedBitfieldIntrin(Tuple *t)
{
    if (t->kind != 0x12)
        return 0;
    switch (t->field_48) {
    case 0x1c8: case 0x1c9: case 0x1ca: case 0x1cb:
    case 0x268: case 0x269: case 0x26a: case 0x26b:
    case 0x2d7: case 0x2d8: case 0x2d9: case 0x2da:
        return 1;
    default:
        return 0;
    }
}
