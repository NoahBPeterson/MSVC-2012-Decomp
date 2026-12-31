// Lowering: the source and destination operands of a call.
// This file declares its own Tuple to give the static callee its public name.
#include "tuple.h"


extern TupleType g_103fa7b8;
void __fastcall LoAddCallScratchRegs(Tuple *t);

// @ 0x100e8c80 exact
void __fastcall LoAddCallSrcDst(Tuple *t)
{
    LoAddCallScratchRegs(t);
    TupleType type = g_103fa7b8;
    Tuple *r = Tuple::MakePhysReg(5, type);
    Tuple::AppendSrc(t, r);
}
