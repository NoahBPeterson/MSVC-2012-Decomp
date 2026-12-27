// Locked and ordered memory accesses, and the fences.
#include "expand.h"
#include "context.h"

// @ 0x1024b580 exact
Tuple *CgiLockAdd(unsigned long opcode, Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *address = args[0];
    Tuple *base = LoMakeTmpVarReg(address->type);
    Tuple::MakeUnary(0x13b, address->type, base, address, Tuple::InsertBefore, instr);
    Tuple *memory = Tuple::MakeIndir(0x4fe, type, 0, 0, base, 0, CgiGetSrcPasIndex(instr), 0xff);
    memory->memFlags |= 0x100;
    return Tuple::Volatilize(Tuple::MakeBinary(opcode, type, memory, Tuple::Copy(memory, MEMPOOL_0), args[1],
                                               Tuple::InsertBefore, instr), 0);
}

// @ 0x1024f030 forced frame align pad; reg k0 ebx; reg _value$1#3 ecx
Tuple *CgiStoreRel(Tuple *instr, Tuple **args)
{
    Tuple *value = args[1];
    Tuple *address = args[0];
    TupleType type = value->type;
    Tuple *base = LoMakeTmpVarReg(address->type);
    Tuple::MakeUnary(0x13b, address->type, base, address, Tuple::InsertBefore, instr);
    CContext *state = &tlsContext;
    __assume(state != 0);
    unsigned pas = state->optimizing && !FWvmSafe.value ? 1 : 0;
    Tuple *memory = Tuple::MakeIndir(0x4fe, type, 0, 0, base, 0, pas, 0xff);
    memory->memFlags |= 0x100;
    if (value->kind != KIND_REG) {
        value = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, value, args[1], Tuple::InsertBefore, instr);
    }
    return Tuple::Volatilize(Tuple::MakeUnary(0x4ef, type, memory, value, Tuple::InsertBefore, instr), 0);
}

// A locked or of 0 to the top of the stack.
// @ 0x1024a620 forced frame align on
Tuple *CgiFastStoreFence(Tuple *instr)
{
    TupleType type = g_103fa5e4;
    Tuple *memory = Tuple::MakeIndir(0x4fe, type, 0, 0, Tuple::MakePhysReg(5, g_103fa5e8), 0, 6, 0xff);
    memory->memFlags |= 0x100;
    Tuple *t = Tuple::Volatilize(Tuple::MakeBinary(0x125, type, memory, memory, Tuple::MakeIntConst(type, 0),
                                                   Tuple::InsertBefore, instr), 0);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        if (instr->dst)
            Tuple::AppendDst(t, instr->dst);
        if (instr->src)
            Tuple::AppendSrc(t, instr->src);
    }
    return t;
}

// The variables the fence orders: the ones it names, or all of them.
static __forceinline Tuple *FencedVariables(Tuple *leaf)
{
    return leaf ? Tuple::UseLeaf(leaf) : Tuple::MakeSymSet(1);
}

// @ 0x1024c950 forced frame align pad; prio _instr$1 last; reg _src$1 ebx; reg _dst$1 edi
Tuple *CgiMakeFence(Tuple *instr)
{
    unsigned long opcode;
    Tuple *dst = 0;
    Tuple *src = 0;
    switch (instr->intrinNum) {
    case 0x20e:
        opcode = 0x286;
        src = FencedVariables(instr->src);
        break;
    case 0x324:
        opcode = 0x116;
        dst = FencedVariables(instr->dst);
        break;
    case 0x325:
        opcode = 0x135;
        src = FencedVariables(instr->src);
        dst = FencedVariables(instr->dst);
        break;
    default:
        opcode = 0x1a8;
        src = FencedVariables(instr->src);
        dst = FencedVariables(instr->dst);
        break;
    }
    Tuple *t = Tuple::MakeInstr(opcode, instr->type, Tuple::InsertBefore, instr);
    if (dst)
        Tuple::AppendDst(t, dst);
    if (src)
        Tuple::AppendSrc(t, src);
    return t;
}
