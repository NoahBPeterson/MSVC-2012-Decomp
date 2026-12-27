// Returns the initial available register bit vector for a linear-scan interval.
#include "context.h"
struct tagBV;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    TupleType type; // 0x00
};

struct tagSYM {
    TupleType type;   // 0x00
    char pad_04[0x60];
};

struct tagLSRAINTERVAL {
    Tuple *tuple;     // 0x00
    char pad_04[0x10];
    int regId;        // 0x14
};

extern TupleType g_103fa330[];

int __fastcall NColMdGetRegClassIndexFromType(TupleType type);
tagBV *__fastcall NColMdGetInitialRegisters(TupleType type);

// @ 0x1009cbe0 forced 0,1,3,2; frame align pad
tagBV *__fastcall LsraRegInitAvail(tagLSRAINTERVAL *iv)
{
    Tuple *t = iv->tuple;
    TupleType type;
    if (t)
        type = t->type;
    else
        type = tlsContext.registers[iv->regId].type;
    int cls = NColMdGetRegClassIndexFromType(type);
    return NColMdGetInitialRegisters(g_103fa330[cls]);
}
