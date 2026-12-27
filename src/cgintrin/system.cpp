// Expansions of the intrinsics that reach the machine's own registers: control registers, flags, ports, MSRs.
#include "expand.h"
#include "context.h"

// @ 0x1024d720 forced conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; frame align pad
Tuple *CgiMonitor(Tuple *instr, Tuple **const args)
{
    CContext *state = &tlsContext;
    Tuple *address = CgiLoadPrecolored(1, ((TupleType &)state->pointerType), args[0], instr);
    Tuple *extensions = CgiLoadPrecolored(2, g_103fa5e4, args[1], instr);
    Tuple *hints = CgiLoadPrecolored(3, g_103fa5e4, args[2], instr);
    Tuple *t = Tuple::MakeMultiSrc(0x13a, g_103fa5e4, address, extensions, hints, 0, 0, Tuple::InsertBefore, instr);
    CgiTransferPAS(t, instr);
    return t;
}

// @ 0x1024b1d0 forced frame align pad; reg _instr$1 ecx
Tuple *CgiInvlpga(Tuple *instr, Tuple **args)
{
    Tuple *address = CgiLoadPrecolored(1, *(TupleType *)&tlsContext.pointerType, args[0], instr);
    Tuple *space = CgiLoadPrecolored(2, g_103fa5c4, args[1], instr);
    Tuple *t = Tuple::MakeUnaryNoDst(0x220, g_103fa5ec, address, Tuple::InsertAfter, instr);
    Tuple::AppendSrc(t, space);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
        Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    }
    return t;
}

// @ 0x1024fd10 forced frame align pad; reg s21 ecx
Tuple *CgiWriteCR(unsigned long reg, Tuple *instr, Tuple **args)
{
    Tuple *value = args[0];
    if (value->kind != KIND_REG) {
        Tuple *result = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, result, args[0], Tuple::InsertBefore, instr);
        value = result;
    }
    Tuple *t = Tuple::MakeUnary(0x158, g_103fa5e8, Tuple::MakePhysReg(reg, g_103fa5e8), value, Tuple::InsertBefore,
                                instr);
    if (tlsContext.optimizing && !FWvmSafe.value)
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    return t;
}

// The write changes how every SSE instruction rounds, so it counts as setting all of the registers 0x90 to 0x9f.
// @ 0x1024eca0 exact
Tuple *CgiSetCSR(Tuple *instr, int, Tuple **const args)
{
    Tuple *memory = Tuple::MakeTmpVar(g_103fa5c4);
    Tuple::MakeUnary(0x13b, g_103fa5c4, memory, args[0], Tuple::InsertBefore, instr);
    memory->memFlags |= 0x100;
    Tuple *t = Tuple::Volatilize(Tuple::MakeUnary(0x10e, g_103fa5c4, Tuple::MakePhysReg(0x160, g_103fa5c4), memory,
                                                  Tuple::InsertBefore, instr), 1);
    tagBV *registers = BvAllocPbv(MEMPOOL_1);
    registers->field_4 = 1;
    for (unsigned reg = 0x90; reg <= 0x9f; ++reg)
        SbvSetBit(registers, reg);
    Tuple::AppendDst(t, Tuple::MakeRegSet(registers));
    return t;
}

// @ 0x1024ab60 forced conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; frame align pad
Tuple *CgiInOutString(Tuple *instr, Tuple **args, TupleType type, unsigned long opcode)
{
    Tuple *t = Tuple::MakeMultiSrc(opcode, type, LoForceOprToType(args[0], g_103fa5e0, instr), args[1],
                                   LoForceOprToType(args[2], g_103fa5e8, instr), 0, 0, Tuple::InsertBefore, instr);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple *leaf;
        for (leaf = instr->src; leaf; leaf = leaf->next)
            if (leaf->kind == KIND_SYMSET)
                Tuple::AppendSrc(t, leaf);
        for (leaf = instr->dst; leaf; leaf = leaf->next)
            if (leaf->kind == KIND_SYMSET)
                Tuple::AppendDst(t, leaf);
    }
    return t;
}

// The flags reach their variable through the stack: pushfq, then a pop.
// @ 0x1024e1f0 forced 0,2,3,4,5,6,1,7; frame align pad
Tuple *CgiReadEflags(Tuple *instr)
{
    Tuple *dst = instr->dst;
    if (!dst)
        return instr->next;
    unsigned char kind = dst->kind;
    if (kind == KIND_SYMSET)
        return instr->next;
    Tuple::MakeBinary(0x1fe, g_103fa5e8, Tuple::MakePhysReg(5, g_103fa5e8), Tuple::MakePhysReg(0x161, g_103fa608),
                      Tuple::MakePhysReg(5, g_103fa5e8), Tuple::InsertBefore, instr);
    Tuple *t = Tuple::MakeUnary(0x1d4, g_103fa5e8, instr->dst, Tuple::MakePhysReg(5, g_103fa5e8), Tuple::InsertBefore,
                                instr);
    Tuple::AppendDst(t, Tuple::MakePhysReg(5, g_103fa5e8));
    if (tlsContext.optimizing && !FWvmSafe.value)
        Tuple::AppendSrc(t, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
    return t;
}

// @ 0x1024fe30 forced frame align pad; reg s27 ecx
Tuple *CgiWriteEflags(Tuple *instr, Tuple **args)
{
    Tuple *value = args[0];
    if (value->kind != KIND_REG) {
        Tuple *result = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, result, args[0], Tuple::InsertBefore, instr);
        value = result;
    }
    Tuple::MakeBinary(0x1fd, g_103fa5e8, Tuple::MakePhysReg(5, g_103fa5e8), value, Tuple::MakePhysReg(5, g_103fa5e8),
                      Tuple::InsertBefore, instr);
    Tuple *t = Tuple::MakeUnary(0x1d5, g_103fa5e8, Tuple::MakePhysReg(0x161, g_103fa608), value, Tuple::InsertBefore,
                                instr);
    Tuple::AppendDst(t, Tuple::MakePhysReg(5, g_103fa5e8));
    if (tlsContext.optimizing && !FWvmSafe.value)
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    return t;
}

// @ 0x1024ac10 exact
Tuple *CgiInP(Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *result = LoMakeTmpVarReg(type);
    result->reg = RegGetSubReg(&tlsContext.registers[1], (type.bits & 0xfff) * 8, 0);
    Tuple *t = Tuple::MakeUnary(0xf8, type, result, LoForceOprToType(args[0], g_103fa5e0, instr), Tuple::InsertBefore,
                                instr);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    }
    Tuple *dst = instr->dst;
    if (!dst || !HasSymbol(dst))
        dst = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertBefore, instr);
    return t;
}

// wrmsr takes the value in two halves.
// @ 0x10250090 forced frame align on; conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; reg s456 esi; reg t356 ecx; reg t306 edx; reg s459 ecx; reg t297 ecx; reg s454 edx
Tuple *CgiWriteMSR(Tuple *instr, Tuple **args)
{
    Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
    Tuple::MakeUnary(0x13b, g_103fa5e8, low, args[1], Tuple::InsertBefore, instr);
    Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
    Tuple::MakeUnary(0x13b, g_103fa5e8, high, low, Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x28a, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5dc, 32), Tuple::InsertBefore, instr);
    low = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(low->sym, g_103fa5e4, 4, 0), 0);
    high = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(high->sym, g_103fa5e4, 4, 0), 0);
    return Tuple::MakeMultiSrc(0x2b0, g_103fa5e4, LoForceOprToType(args[0], g_103fa5e4, instr), low, high, 0, 0,
                               Tuple::InsertBefore, instr);
}
