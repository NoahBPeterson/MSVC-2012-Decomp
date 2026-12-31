// Lowering of alloca stack probe touch (cgintrin.obj).
#include "tuple.h"

struct tagSYM;


Tuple *__fastcall LoMakeTmpVarReg(TupleType type);

extern TupleType g_103fa5c4;
extern TupleType g_103fa5e8;

// @ 0x10248f00 exact
void __fastcall CgiAllocaTouch(Tuple *instr, Tuple *base)
{
    if (!base)
        base = Tuple::MakePhysReg(5, g_103fa5e8);
    Tuple *tmp = LoMakeTmpVarReg(g_103fa5c4);
    Tuple::MakeUnary(0x13b, g_103fa5c4, tmp, Tuple::MakeIndir(0x4fe, g_103fa5c4, 0, 0, base, 0, 4, 0xff),
                     Tuple::InsertBefore, instr);
    Tuple *ex = Tuple::MakeExcept(0x577, g_103fa5c4);
    Tuple::AppendSrc(ex, tmp);
    Tuple::AppendDst(ex, Tuple::MakeSymSet(4));
    Tuple::InsertBefore(instr, ex);
}
