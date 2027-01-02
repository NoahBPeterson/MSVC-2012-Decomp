// Returns the initial available register bit vector for a linear-scan interval.
#include "context.h"
#include "symbol.h"
#include "tuple.h"
struct tagBV;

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
    TupleType type(0);
    if (t)
        type = *(TupleType *)&t->field_0;
    else
        type = tlsContext.registers[iv->regId].type;
    int cls = NColMdGetRegClassIndexFromType(type);
    return NColMdGetInitialRegisters(g_103fa330[cls]);
}
