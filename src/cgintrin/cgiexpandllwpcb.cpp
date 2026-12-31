// Expands llwpcb: the control block address goes into a temporary, and the instruction reads and writes all memory.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5bc;
extern TupleType g_103fa5ec;
unsigned long LoMOVorLEA(Tuple *);
// @ 0x10249c30 exact
Tuple *CgiExpandLLWPCB(Tuple *t, Tuple **args)
{
    Tuple *load = Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc), args[0], Tuple::InsertBefore, t);
    Tuple *instr = Tuple::MakeUnaryNoDst(0x46b, g_103fa5ec, load->dst, Tuple::InsertBefore, t);
    Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
    Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    return instr;
}
