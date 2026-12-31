// Expands a read of the control and status register through a volatile temporary.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5c4;
// @ 0x1024a960 exact
Tuple *CgiGetCSR(Tuple *t)
{
    TupleType type = t->type;
    Tuple *value = Tuple::MakeTmpVar(type);
    *(unsigned *)&value->block |= 0x100;
    Tuple *result = Tuple::Volatilize(Tuple::MakeUnary(0x29b, type, value, Tuple::MakePhysReg(0x160, g_103fa5c4), Tuple::InsertBefore, t), 1);
    if (t->dst)
        result = Tuple::Volatilize(Tuple::MakeUnary(0x13b, type, Tuple::UseLeaf(t->dst), value, Tuple::InsertBefore, t), 1);
    return result;
}
