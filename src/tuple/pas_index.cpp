#include "tuple.h"
#include "context.h"
int ItfIsTooBigPasIndex(unsigned);

// @ 0x10139c70 forced 0,2,4,8,9,5,7,6,10,11,12,13,3,1
int Tuple::CallReferenceTooBigPasIndex(Tuple *call)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (!state->hasPas)
        return 0;
    Tuple *operand = call->kind == 0xe ? call->src->next : call->src;
    for (; operand; operand = operand->next)
        if (operand->kind == KIND_PAS && ItfIsTooBigPasIndex(operand->field_24))
            return 1;
    return 0;
}
