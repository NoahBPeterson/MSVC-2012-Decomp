// Expands the read of the FS or GS base into a move from that segment base register.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5c8;
// @ 0x1024e2f0 exact
Tuple *CgiReadFSGSBase(Tuple *t)
{
    unsigned short number = t->intrinNum;
    Tuple *dst = t->dst;
    unsigned long opcode = 0x46f + (number > 0x919);
    if (!dst)
        return t->next;
    Tuple::UnlinkDst(t, dst);
    unsigned long reg = (opcode != 0x46f) + 0x49;
    Tuple *base = Tuple::MakePhysReg(reg, g_103fa5c8);
    return Tuple::MakeUnary(opcode, t->type, dst, base, Tuple::InsertBefore, t);
}
