// Expands a double-precision right shift through a temporary of the result type.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5dc;
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
Tuple *LoAssignResult(Tuple *, Tuple *, Tuple *);
// @ 0x1024edf0 exact
Tuple *CgiShiftRightDoublePrecision(Tuple *t, Tuple **const args)
{
    if (!t->dst)
        return t->next;
    TupleType type = t->type;
    Tuple *low = args[0];
    Tuple *high = args[1];
    Tuple *count = LoForceOprToType(args[2], g_103fa5dc, t);
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, result, low, Tuple::InsertBefore, t);
    Tuple::MakeTernary(0x28b, type, result, result, high, count, Tuple::InsertBefore, t);
    return LoAssignResult(t->dst, result, t);
}
