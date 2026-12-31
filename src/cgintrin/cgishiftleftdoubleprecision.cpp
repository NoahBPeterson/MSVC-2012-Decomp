// Expands a double-precision left shift through a temporary of the result type.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *LoAssignResult(Tuple *, Tuple *, Tuple *);
// @ 0x1024ed60 exact
Tuple *CgiShiftLeftDoublePrecision(Tuple *t, Tuple **const args)
{
    if (!t->dst)
        return t->next;
    TupleType type = t->type;
    Tuple *high = args[0];
    Tuple *low = args[1];
    Tuple *count = args[2];
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, result, low, Tuple::InsertBefore, t);
    Tuple::MakeTernary(0x289, type, result, result, high, count, Tuple::InsertBefore, t);
    return LoAssignResult(t->dst, result, t);
}
