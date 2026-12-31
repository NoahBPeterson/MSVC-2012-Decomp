// Expands invlpg: the address goes into a register and the instruction gets a byte operand through it.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5cc;
Tuple *LoMakeTmpVarReg(TupleType);
// @ 0x1024b150 exact
Tuple *CgiInvlpg(Tuple *t, Tuple **args)
{
    TupleType type = args[0]->type;
    Tuple *address = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, address, args[0], Tuple::InsertBefore, t);
    return Tuple::MakeUnaryNoDst(0xfd, t->type, Tuple::MakeIndir(0x4fe, g_103fa5cc, 0, 0, address, 0, 1, 0xff), Tuple::InsertBefore, t);
}
