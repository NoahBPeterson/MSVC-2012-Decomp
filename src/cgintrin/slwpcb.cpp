// Lowering of SLWPCB intrinsic (cgintrin.obj).
#include "tuple.h"
struct tagSYM;



extern TupleType g_103fa5bc;
extern TupleType g_103fa5ec;

// @ 0x1024a040 exact
Tuple *__fastcall CgiExpandSLWPCB(Tuple *self, Tuple **args)
{
    (void)args;
    Tuple *tmp = Tuple::MakeTmpInstrNoSrc(0x46c, self->type, Tuple::InsertBefore, self);
    Tuple *result;
    if (self->dst && self->dst->kind != 0xb) {
        result = Tuple::MakeUnary(0x13b, g_103fa5bc, self->dst, tmp->dst, Tuple::InsertBefore, self);
    } else {
        Tuple *except = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(except, tmp->dst);
        Tuple::InsertAfter(self, except);
        result = except;
    }
    Tuple::AppendSrc(tmp, Tuple::MakeSymSet(1));
    Tuple::AppendDst(tmp, Tuple::MakeSymSet(1));
    return result;
}
