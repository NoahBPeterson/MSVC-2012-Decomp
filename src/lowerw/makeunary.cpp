// Unary-operation lowering in lowerw.obj.
#include "tuple.h"
#include "context.h"

// @ 0x100ebdf0 forced frame align pad
Tuple *__fastcall WvmMakeUnary(unsigned long opcode, TupleType type, Tuple *src)
{
    CContext *state = &tlsContext;
    __assume(state != 0); // Materialize the state pointer at TLS offset 8.
    return Tuple::MakeUnaryNoDst(opcode, type, src, Tuple::InsertBefore, state->insertPlace);
}
