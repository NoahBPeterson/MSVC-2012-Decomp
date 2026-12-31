// Expands a virtual-machine invalidate instruction with a register and a memory operand.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103fa5e8;
Tuple *CgiGenIndirectionResult(Tuple *, TupleType, Tuple *, int);
Tuple *CgiVmInstrGenerateDst(Tuple *, Tuple *);
// @ 0x1024fb80 forced frame align pad
Tuple *CgiVmInv(Tuple *t, Tuple **args, unsigned long opcode)
{
    Tuple *memory = CgiGenIndirectionResult(args[1], g_103fa5e8, t, 0);
    Tuple *instr = Tuple::MakeInstr(opcode, g_103fa5e8, Tuple::InsertAfter, t);
    Tuple::AppendSrc(instr, args[0]);
    Tuple::AppendSrc(instr, memory);
    return CgiVmInstrGenerateDst(t, instr);
}
