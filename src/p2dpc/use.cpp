// UseArray and UseDwordType of the DPC code emitter.
#include "tuple.h"

struct tagSYM {
    TupleType type;
    char pad[8];
    Tuple *field_c;
};

class DPCCodeEmitter {
protected:
    static int __fastcall UseArray(tagSYM *sym);
    static int __fastcall UseDwordType(Tuple *t);
    static int __fastcall UseDwordType(TupleType type);
};

// Also written as 0x10237920 in src/p2dpc/tupletype.cpp, exact there; that one counts.
int __fastcall DPCCodeEmitter::UseDwordType(Tuple *t)
{
    return UseDwordType(*(TupleType *)((char *)t + 0x10));
}

// @ 0x102372d0 exact
int __fastcall DPCCodeEmitter::UseArray(tagSYM *sym)
{
    int result = 0;
    if (sym->field_c->type.bits != 0 || !UseDwordType(sym->type))
        result = 1;
    return result;
}
