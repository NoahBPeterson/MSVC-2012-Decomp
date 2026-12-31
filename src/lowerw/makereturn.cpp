// Return-instruction lowering in lowerw.obj.
#include "tuple.h"
#include "context.h"

// @ 0x10181960 forced conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2
void __fastcall WvmMakeReturn(unsigned long opcode, TupleType type)
{
    CContext *state = &tlsContext;
    __assume(state != 0); // Materialize the state pointer at TLS offset 8.
    Tuple::MakeReturn(opcode, type, 0, 0, Tuple::InsertBefore, state->insertPlace);
}
