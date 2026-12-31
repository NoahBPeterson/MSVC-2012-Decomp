// Expands a debug break into an interrupt 3, or interrupt 0x2c for the other intrinsic.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5c4;
extern TupleType g_103fa608;
// @ 0x102499e0 forced frame align on
Tuple *CgiDebugBreak(Tuple *t)
{
    unsigned short number = t->intrinNum;
    int vector = number != 0x21f ? 0x2c : 3;
    Tuple *trap = Tuple::MakeUnaryNoDst(0xfa, g_103fa5c4, Tuple::MakeIntConst(g_103fa5c4, vector), Tuple::InsertBefore, t);
    Tuple::AppendDst(trap, Tuple::MakePhysReg(0x161, g_103fa608));
    return trap;
}
