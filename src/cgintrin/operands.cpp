// Expansions that turn into one instruction once their operands are registers or memory.
#include "expand.h"

// @ 0x1024a8a0 forced frame align pad
Tuple *CgiGenIndirectionResult(Tuple *address, TupleType type, Tuple *where, int isVolatile)
{
    Tuple *result;
    if (address->kind == KIND_SYM_ADDRESS) {
        tagSYM *sym = SymMakeEquiv(address->sym, type, type.Size(), 0);
        result = Tuple::MakeSym(SymExtractOpcode[sym->kind], type, sym);
    } else {
        if (address->kind != KIND_REG) {
            Tuple *base = LoMakeTmpVarReg(g_103fa5e8);
            Tuple::MakeUnary(0x13b, g_103fa5e8, base, address, Tuple::InsertBefore, where);
            address = base;
        }
        result = Tuple::MakeIndir(0x4fe, type, 0, 0, Tuple::UseLeaf(address), 0, 1, 0xff);
    }
    if (isVolatile)
        result->memFlags |= 0x100;
    return result;
}

// @ 0x1024f520 exact
Tuple *CgiUnaryInstr(Tuple *instr, Tuple **args, unsigned long opcode)
{
    Tuple *dst = instr->dst;
    TupleType type = instr->type;
    Tuple *source = RegisterOrMemory(args[0], instr);
    Tuple *t = Tuple::MakeUnary(opcode, type, dst, source, Tuple::InsertBefore, instr);
    if (Opcode_dope[opcode] & 2)
        Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, g_103fa608));
    return t;
}

// @ 0x10249320 forced frame align pad; reg _first$1 ebx
Tuple *CgiBinaryInstr(Tuple *instr, Tuple **args, unsigned long opcode)
{
    Tuple *first = args[0];
    Tuple *second = args[1];
    Tuple *dst = instr->dst;
    TupleType type = instr->type;
    if (!HasSymbol(dst))
        assert(CGINTRIN_FILE, 0x2f2a);
    second = RegisterOrMemory(second, instr);
    Tuple *t = Tuple::MakeBinary(opcode, type, dst, first, second, Tuple::InsertBefore, instr);
    if (Opcode_dope[opcode] & 2)
        Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, g_103fa608));
    return t;
}

// @ 0x10249690 open 96% regalloc: the same instructions and size; the original loads the spilled temporary for the data into esi after the call of LoMOVorLEA, ours (volatile) before it, which moves the registers of the type copy. With a plain local it stays in esi over the call (94%, all else equal): about 20 shapes of the helper and forced registers, spills and priorities of second, first, instr and the temporaries never split it there. 15 more since: a helper that calls LoMOVorLEA and then reloads gives the load after the call, but reads dst too early. About 50 more: the temporary as a reference, struct, union, array or the reused crc variable, args and instr as restrict pointers, ltcg, each copyprop, cse and other flow site off one by one: with a plain `second` set in both branches all agrees but this one spill (the store after LoMakeTmpVarReg and the load after LoMOVorLEA)
Tuple *CgiCRC32(Tuple *instr, Tuple **args)
{
    Tuple *data = args[1];
    Tuple *crc = args[0];
    Tuple *dst = instr->dst;
    Tuple *first = crc;
    if (!HasSymbol(crc) && crc->kind != KIND_INDIR) {
        first = LoMakeTmpVarReg(crc->type);
        Tuple::MakeUnary(LoMOVorLEA(crc), crc->type, first, crc, Tuple::InsertBefore, instr);
    }
    Tuple *second;
    if (!HasSymbol(data) && data->kind != KIND_INDIR) {
        // volatile: the original stores the temporary on the stack and loads it again for the copy
        Tuple *volatile result = LoMakeTmpVarReg(data->type);
        Tuple::MakeUnary(LoMOVorLEA(data), data->type, second = result, data, Tuple::InsertBefore, instr);
    } else
        second = data;
    return Tuple::MakeBinary(0x2ce, data->type, dst, first, second, Tuple::InsertBefore, instr);
}

// @ 0x1024aab0 exact
Tuple *CgiINVPCID(Tuple *instr, Tuple **args)
{
    Tuple *kind = args[0];
    Tuple *descriptor = RegisterOrMemory(args[1], instr);
    Tuple *t = Tuple::MakeUnaryNoDst(0x4e8, instr->type, kind, Tuple::InsertBefore, instr);
    Tuple::AppendSrc(t, Tuple::MakeIndir(0x4fe, g_103fa5c4, 0, 0, descriptor, 0, 1, 0xff));
    return t;
}
