// Expands a leading-zero or population count into its instruction, which also sets the flags.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa608;
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
// @ 0x1024b290 forced frame align pad
Tuple *CgiLZPopCnt(unsigned long opcode, Tuple *t, Tuple **args, TupleType type)
{
    Tuple *count = Tuple::MakeUnary(opcode, type, t->dst, LoForceOprToType(args[0], type, t), Tuple::InsertBefore, t);
    Tuple::AppendDst(count, Tuple::MakePhysReg(0x161, g_103fa608));
    return count;
}
