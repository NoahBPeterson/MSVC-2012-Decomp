// The remaining cgintrin expansions.
#include "fleet/decls_s032.h"
#include "accessors.h"

CHECKED_READ(field_22)

extern unsigned g_103fa5bc, g_103fa5d8, g_103fa5dc, g_103fa5e4;

// @ 0x1024ff40 open 62% regalloc: the original computes the opcode with a branch and keeps the register in edi
Tuple *CgiWriteFSGSBase(Tuple *instr, Tuple **args)
{
    int reg = (Read_field_22(instr) > 0x91d) ? 0x473 : 0x472;
    Tuple *p = MakePhysReg((reg == 0x473) ? 0x4a : 0x49, *(TupleType *)&g_103fa5c8);
    return MakeUnary(reg, *(TupleType *)&g_103fa5c8, args[0], p, InsertBefore, instr);
}

// @ 0x1024b150 open other: the compiler materializes the constant differently
Tuple *CgiInvlpg(Tuple *instr, Tuple **args)
{
    Tuple *t = MakeUnaryNoDst(0x119, *(TupleType *)&g_103fa5c4, args[0], InsertBefore, instr);
    if (tls_dcfc == 0 && FWvmSafe == 0)
        AppendSrc(t, MakeSymSet(MscGetSrcPasIndex(instr)));
    return t;
}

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

// @ 0x10249ba0 open other: the compiler emits the immediate with a different instruction
Tuple *CgiExpandFastFail(Tuple *instr, Tuple **args)
{
    Tuple *c = MakeIntConst(*(TupleType *)&g_103fa5c4, 0x29);
    return MakeUnaryNoDst(0x50e, *(TupleType *)&g_103fa5c4, c, InsertBefore, instr);
}

// @ 0x1024da40 open other: the compiler uses a different register for the timeout value
Tuple *CgiMwait(Tuple *instr, Tuple **const args)
{
    Tuple *base = CgiLoadPrecolored(0, instr->type, instr, args[0]);
    Tuple *t = MakeMultiSrc(0x168, *(TupleType *)&g_103fa5e4, args[1], 0, 0, 0, base, InsertBefore, instr);
    CgiTransferPAS(t, instr);
    return t;
}

// @ 0x1024a0e0 open other: the compiler computes the TLS offset with a different instruction sequence
Tuple *CgiExpandTLS_Base(Tuple *instr)
{
    if (instr->dst == 0)
        return instr->next;
    Tuple *t = MakeUnary(0x504, instr->type, MakePhysReg(0x161, *(TupleType *)&g_103fa608), instr->dst, InsertBefore, instr);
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

// @ 0x10248dc0 open other: the compiler clears the flags byte of the symbol differently
void CgiAddMask(Tuple *instr, tagSYMBOL *sym, Tuple **result)
{
    tagSYM *v = SymMakeUserVar(sym);
    SymMakeEquiv(v, v, instr->type, 0, 0);
    Tuple *t = MakeSym(0x4fd, instr->type, v);
    AppendSrc(instr, t);
    *result = t;
}
