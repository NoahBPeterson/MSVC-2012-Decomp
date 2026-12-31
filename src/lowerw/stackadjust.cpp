// Stack-adjust instruction lowering in lowerw.obj.
#include "tuple.h"
#include "context.h"


extern TupleType g_103f99c4;


// @ 0x10183070 forced frame align pad
void __fastcall WvmMakeStackAdjust(int x)
{
    CContext *state = &tlsContext;
    Tuple *tail = state->insertPlace;
    Tuple::MakeInstr(0x6c1, *(TupleType *)&g_103f99c4.bits, Tuple::InsertBefore, tail);
    (void)x;
}
