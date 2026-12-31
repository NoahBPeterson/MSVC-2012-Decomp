// Forcing a tuple's source type, copying it first when it is not already compatible.
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_TEMP = 0 };



enum { KIND_CONST_7 = 7, OPCODE_0x514 = 0x514 };

// @ 0x1015da70 forced 0,1,5/2,3,4; reg t171 eax
Tuple *__fastcall LoptForceSrcType(unsigned long opcode, Tuple *t, TupleType type)
{
    Tuple *result = t;
    if (opcode != OPCODE_0x514 && !t->type.IsCompatibleWith(type)) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_TEMP);
        if (copy->kind == KIND_CONST_7)
            copy->ival = Tuple::FixIval(copy->ival, type);
        copy->type = type;
        result = copy;
    }
    return result;
}
