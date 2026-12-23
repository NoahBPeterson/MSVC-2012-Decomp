// Virtual-machine instrinsics and the small helpers that build their tuples.
#include "fleet/decls_s032.h"

// @ 0x1024fb00 exact
Tuple *CgiVmInstrWithDst(Tuple *instr, unsigned long opcode)
{
    Tuple *self = instr;
    return CgiVmInstrGenerateDst(self, MakeInstr(opcode, *(TupleType *)&g_103fa5ec, InsertAfter, self));
}

// @ 0x1024fb30 exact
Tuple *CgiVmInstrWithDstAndSrc(Tuple *instr, unsigned long opcode, Tuple **args)
{
    TupleType indirectionType = *(TupleType *)&g_103fa5e8;
    Tuple *base = CgiGenIndirectionResult(*args, indirectionType, instr, 1);
    return CgiVmInstrGenerateDst(instr, MakeUnaryNoDst(opcode, *(TupleType *)&g_103fa5ec, base, InsertAfter, instr));
}

// @ 0x1024fc60 exact
Tuple *CgiVmWrite(Tuple *instr, Tuple **args)
{
    TupleType instrType = *(TupleType *)&g_103fa5ec;
    Tuple *t = MakeInstr(0x22e, instrType, InsertAfter, instr);
    AppendSrc(t, args[0]);
    AppendSrc(t, args[1]);
    return CgiVmInstrGenerateDst(instr, t);
}

// @ 0x1024fbf0 exact
Tuple *CgiVmRead(Tuple *instr, Tuple **args)
{
    TupleType indirectionType = *(TupleType *)&g_103fa5e8;
    Tuple *base = CgiGenIndirectionResult(args[1], indirectionType, instr, 0);
    TupleType instrType = *(TupleType *)&g_103fa5e8;
    Tuple *t = MakeInstr(0x22d, instrType, InsertAfter, instr);
    AppendSrc(t, args[0]);
    AppendDst(t, base);
    return CgiVmInstrGenerateDst(instr, t);
}
