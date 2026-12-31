// Lowering: making a call tuple and carrying over the register of its tail.
// This file declares its own Tuple to give the static callee its public name.
#include "tuple.h"
#include "context.h"


// @ 0x100e8c10 forced 0,4/1,2,3
Tuple *__fastcall LoMakeCall(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                             unsigned char cc, void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail)
{
    Tuple *call = Tuple::MakeCall(0x18, type, a, b, 0, Tuple::InsertBefore, tail);
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->profileMode != 0 && (tail->flags & 1) && tail->reg) {
        call->reg = tail->reg;
        tail->reg = 0;
    }
    return call;
}
