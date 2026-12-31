// Expands a fast fail into interrupt 0x29 with the failure code in its register.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5e8;
extern TupleType g_103fa5c4;
extern TupleType g_103fa608;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
// @ 0x10249ba0 forced frame align on
Tuple *CgiExpandFastFail(Tuple *t, Tuple **args)
{
    Tuple *code = CgiLoadPrecolored(2, g_103fa5e8, args[0], t);
    Tuple *trap = Tuple::MakeUnaryNoDst(0xfa, g_103fa5c4, Tuple::MakeIntConst(g_103fa5c4, 0x29), Tuple::InsertAfter, t);
    Tuple::AppendDst(trap, Tuple::MakePhysReg(0x161, g_103fa608));
    Tuple::AppendSrc(trap, code);
    return trap;
}
