// Virtual-machine instrinsics and the small helpers that build their tuples.
#include "fleet/decls_s032.h"

// @ 0x1024fb00 exact
Tuple *CgiVmInstrWithDst(Tuple *instr, unsigned long opcode)
{
    Tuple *self = instr;
    return CgiVmInstrGenerateDst(self, Tuple::MakeInstr(opcode, *(TupleType *)&g_103fa5ec, Tuple::InsertAfter, self));
}

// @ 0x1024fb30 exact
Tuple *CgiVmInstrWithDstAndSrc(Tuple *instr, unsigned long opcode, Tuple **args)
{
    TupleType indirectionType = *(TupleType *)&g_103fa5e8;
    Tuple *base = CgiGenIndirectionResult(*args, indirectionType, instr, 1);
    return CgiVmInstrGenerateDst(instr, Tuple::MakeUnaryNoDst(opcode, *(TupleType *)&g_103fa5ec, base, Tuple::InsertAfter, instr));
}

// @ 0x1024fc60 exact
Tuple *CgiVmWrite(Tuple *instr, Tuple **args)
{
    TupleType instrType = *(TupleType *)&g_103fa5ec;
    Tuple *t = Tuple::MakeInstr(0x22e, instrType, Tuple::InsertAfter, instr);
    Tuple::AppendSrc(t, args[0]);
    Tuple::AppendSrc(t, args[1]);
    return CgiVmInstrGenerateDst(instr, t);
}

// @ 0x1024fbf0 exact
Tuple *CgiVmRead(Tuple *instr, Tuple **args)
{
    TupleType indirectionType = *(TupleType *)&g_103fa5e8;
    Tuple *base = CgiGenIndirectionResult(args[1], indirectionType, instr, 0);
    TupleType instrType = *(TupleType *)&g_103fa5e8;
    Tuple *t = Tuple::MakeInstr(0x22d, instrType, Tuple::InsertAfter, instr);
    Tuple::AppendSrc(t, args[0]);
    Tuple::AppendDst(t, base);
    return CgiVmInstrGenerateDst(instr, t);
}
