// The remaining cgintrin expansions.
#include "fleet/decls_s032.h"
#include "accessors.h"

CHECKED_READ(field_22)

extern unsigned g_103fa5bc, g_103fa5d8, g_103fa5dc, g_103fa5e4;

// @ 0x102492a0 open regalloc: the original keeps the opcode in a different register across the call
Tuple *CgiBinaryImmInstr(Tuple *instr, Tuple **args, unsigned long opcode)
{
    Tuple *t = MakeBinary(opcode, instr->type, args[0], args[1], InsertBefore, instr);
    AppendDst(t, instr->dst);
    return t;
}

// @ 0x1024efa0 open other: the compiler keeps the temporary in a different register
Tuple *CgiSqrt(Tuple *instr, Tuple **args)
{
    Tuple *t = MakeUnary(0x13c, instr->type, args[0], 0, InsertBefore, instr);
    AppendDst(t, instr->dst);
    return t;
}

// @ 0x1024d9b0 open other: the compiler uses a different multiply instruction
Tuple *CgiMulH(unsigned long opcode, Tuple *instr, Tuple **args)
{
    Tuple *reg = MakePhysReg(0x4fb, instr->type);
    Tuple *t = MakeBinary(opcode, instr->type, reg, args[0], InsertBefore, instr);
    AppendDst(t, instr->dst);
    return t;
}

// @ 0x10249a60 open other: the compiler emits setcc instead of sbb/neg
Tuple *CgiEnableDisable(unsigned long opcode, Tuple *instr)
{
    Tuple *t = MakeInstrNoSrc(opcode, InsertBefore, instr, *(TupleType *)&g_103fa608);
    if (tls_dcfc == 0 && FWvmSafe == 0) {
        AppendSrc(t, MakeSymSet(MscGetSrcPasIndex(instr)));
        AppendDst(t, MakeSymSet(MscGetDstPasIndex(instr)));
    }
    return t;
}

// @ 0x1024f130 open other: the compiler keeps the direction flag in a different register
Tuple *CgiStos(Tuple *instr, TupleType type, Tuple **const args)
{
    Tuple *t = MakeMultiSrc(0x20f, type,
        LoForceOprToType(instr, args[0], type, *(TupleType *)&g_103fa5e8),
        LoForceOprToType(instr, args[1], type, *(TupleType *)&g_103fa5e8), 0, 0, 0, InsertBefore, instr);
    if (tls_dcfc == 0 && FWvmSafe == 0)
        AppendDst(t, MakeSymSet(MscGetDstPasIndex(instr)));
    return t;
}

// @ 0x1024d690 open regalloc: the original keeps the zero constant in ebx across calls
Tuple *CgiMemcmpReturnZero(Tuple *instr)
{
    return MakeInstrNoSrc(0x110, InsertBefore, instr, instr->type);
}

// @ 0x1024fdd0 open regalloc: the original keeps the argument array in edi across the loop
Tuple *CgiWriteDR(Tuple *instr, Tuple **args)
{
    return CgiWriteCR(instr, args);
}
