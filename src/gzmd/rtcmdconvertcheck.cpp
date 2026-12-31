// Inserts a call to the runtime check of a narrowing conversion that loses data.
#include "tuple.h"
#include "context.h"
extern TupleType g_103fa6f8;
Tuple *RtcMDGetOverflowFnName(Tuple *);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long MapOpcode(unsigned long);
Tuple *LoLowerTuple(Tuple *);
// @ 0x10154ff0 forced 0,1,4/2,3
int RtcMDConvertCheck(Tuple *t)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    Tuple *src = t->src;
    if (!state->putShorteningConverts)
        return 0;
    if (t->type.size() >= src->type.size())
        return 0;
    Tuple *name = RtcMDGetOverflowFnName(t);
    Tuple *value = Tuple::MakeTmpUnary(0x50d, src->type, src, Tuple::InsertBefore, t);
    Tuple *call = Tuple::MakeCall(0x545, g_103fa6f8, 0, name, 4, Tuple::InsertAfter, value);
    Tuple::AppendSrc(call, value->dst);
    Tuple::AppendDst(call, LoMakeTmpVarReg(t->type));
    Tuple::ReplaceSrc(t, src, call->dst);
    t->opcode = MapOpcode(0x510);
    LoLowerTuple(call);
    LoLowerTuple(t);
    return 1;
}
