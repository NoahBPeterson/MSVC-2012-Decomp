#include "tuple.h"
#include "context.h"

struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *result;
};
tagSYM *SymMakeUserVar(tagSYMBOL *);

// @ 0x100be590 forced 0,1,2,6,10,9,3,4,5,7,8
int MscHasStructParam(int attributes, TupleType type, unsigned long size)
{
    switch (type.BaseType()) {
    case 5:
        return (attributes & 0x1c) == 8;
    case 6:
        if (size && size <= 8 && !(size & (size - 1)))
            return 0;
        if (!tlsContext.managed)
            return 1;
        break;
    case 7:
        // An explicit return keeps the third decrement in the switch dispatch.
        return 0;
    }
    return 0;
}

// @ 0x1019ffd0 forced 0,2,1
void MscStructParam(tagFUNC *function, Tuple *call)
{
    if (function->result) {
        CContext *state = &tlsContext;
        tagSYM *sym = SymMakeUserVar(function->result);
        Tuple *param = Tuple::MakeSym(0x4fc, (const TupleType &)state->pointerType, sym);
        param->operandFlags |= 0x40;
        param->next = call->parameters;
        call->parameters = param;
    }
}

// @ 0x10188e60 forced 0,1,8,9,2,3,4,5,6,7
unsigned char MscRestrictAlign(TupleType type, unsigned char alignment)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) &&
        (1i64 << (unsigned char)(alignment - 1)) > 8) {
        unsigned log = 0;
        for (unsigned n = 8; n >>= 1; )
            ++log;
        return (unsigned char)log + 1;
    }
    return alignment;
}
