// Expands the write of the FS or GS base into a move to that segment base register.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5c8;
// @ 0x1024ff40 exact
Tuple *CgiWriteFSGSBase(Tuple *t, Tuple **args)
{
    unsigned long opcode;
    unsigned long reg;
    unsigned short number = t->intrinNum;
    if (number > 0x91d) {
        opcode = 0x473;
        reg = 0x4a;
    } else {
        opcode = 0x472;
        reg = 0x49;
    }
    Tuple *base = Tuple::MakePhysReg(reg, g_103fa5c8);
    return Tuple::MakeUnary(opcode, args[0]->type, base, args[0], Tuple::InsertBefore, t);
}
