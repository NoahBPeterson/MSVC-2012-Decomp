#include "symbol.h"
#include "tuple.h"

Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
void GoptRemove(Tuple *);


// @ 0x101580d0 exact
Tuple *GoptGenerateConvert(TupleType type, Tuple *value, Tuple *before)
{
    Tuple *prev = before->prev;
    RdrAddCvts(&value, type, &prev);
    return value;
}

// @ 0x10156350 forced 0,5,1,2,3,4,6
void GoptUnlinkAndFreeArgs(Tuple *call)
{
    for (Tuple *arg = call->src; arg; arg = arg->next) {
        if (arg->kind != KIND_PAS && !((1u << arg->kind) & 0x180))
            GoptRemove(arg->sym->definition);
    }
}
