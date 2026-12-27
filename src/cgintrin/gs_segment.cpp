// Reads and writes relative to the gs segment.
#include "expand.h"
#include "context.h"

// @ 0x1024e360 forced frame align pad; spill k0; reg _pas$1 ecx; reg _address$1 edx; reg _instr$1#2 eax
Tuple *CgiReadGS(Tuple *instr, Tuple **args)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    unsigned pas = state->optimizing && !FWvmSafe.value ? MscGetSrcPasIndex(instr) : 1;
    Tuple *address = args[0];
    TupleType type = instr->type;
    Tuple *memory;
    if (address->kind == KIND_CONST)
        memory = Tuple::MakeIndir(0x504, type, 0, (long)address->value, 0, 0, pas, 0xff);
    else
        memory = Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, pas, 0xff);
    memory->memFlags = (memory->memFlags & ~0x400) | 0x1900;
    Tuple *value = LoMakeTmpVarReg(type);
    Tuple *t = Tuple::Volatilize(Tuple::MakeUnary(0x13b, type, value, memory, Tuple::InsertBefore, instr), 0);
    Tuple::MakeUnary(0x13b, type, instr->dst, value, Tuple::InsertBefore, instr);
    return t;
}

// @ 0x1024ffa0 forced frame align pad; reg k0 edi; reg _pas$1 ecx; reg _address$1 edx
Tuple *CgiWriteGS(Tuple *instr, Tuple **args)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    unsigned pas = state->optimizing && !FWvmSafe.value ? MscGetDstPasIndex(instr) : 1;
    Tuple *address = args[0];
    TupleType type = args[1]->type;
    Tuple *memory;
    if (address->kind == KIND_CONST)
        memory = Tuple::MakeIndir(0x504, type, 0, (long)address->value, 0, 0, pas, 0xff);
    else
        memory = Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, pas, 0xff);
    memory->memFlags = (memory->memFlags & ~0x400) | 0x1900;
    Tuple *value = LoMakeTmpVarReg(type);
    Tuple *t = Tuple::MakeUnary(0x13b, type, value, args[1], Tuple::InsertBefore, instr);
    Tuple::Volatilize(Tuple::MakeUnary(0x13b, type, memory, value, Tuple::InsertBefore, instr), 0);
    return t;
}

// Adds to memory in the segment, or increments it when there is nothing to add.
// @ 0x1024ad20 forced frame align pad
Tuple *CgiIncAddGS(Tuple *instr, Tuple *address, Tuple *addend, TupleType type)
{
    CContext *state = &tlsContext;
    unsigned pas = state->optimizing && !FWvmSafe.value ? MscGetDstPasIndex(instr) : 1;
    Tuple *memory;
    if (address->kind == KIND_CONST)
        memory = Tuple::MakeIndir(0x504, type, 0, (long)address->value, 0, 0, pas, 0xff);
    else {
        if (!HasSymbol(address)) {
            Tuple *base = LoMakeTmpVarReg(g_103fa5e4);
            Tuple::MakeUnary(0x13b, g_103fa5e4, base, address, Tuple::InsertBefore, instr);
            address = base;
        }
        memory = Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, pas, 0xff);
    }
    memory->memFlags = (memory->memFlags & ~0x400) | 0x1900;
    if (addend)
        return Tuple::MakeBinary(3, type, memory, memory, addend, Tuple::InsertBefore, instr);
    return Tuple::MakeUnary(0xf7, type, memory, memory, Tuple::InsertBefore, instr);
}
