// Lowers an interlocked and, or or xor: the locked instruction alone when nobody reads the old value, else a loop
// around a locked compare-exchange.
#include "expand_memory.h"
#include "context.h"

static __forceinline unsigned SourcePas(Tuple *instr)
{
    if (tlsContext.optimizing && !FWvmSafe.value)
        return MscGetSrcPasIndex(instr);
    return 0;
}

// @ 0x1024b9f0 forced frame align pad; reg s938 eax
Tuple *CgiLockOp(unsigned long opcode, unsigned long lockedOpcode, Tuple *instr, Tuple **args, int returnsBit,
                 int prefetch)
{
    int wantsBit = 0;
    if (returnsBit)
        wantsBit = 1;
    Tuple *address = args[0];
    Tuple *value = args[1];
    TupleType type = instr->type;
    Tuple *base = LoMakeTmpVarReg(address->type);
    Tuple::MakeUnary(0x13b, address->type, base, address, Tuple::InsertBefore, instr);
    Tuple *memory = Tuple::MakeIndir(0x4fe, type, 0, 0, base, 0, SourcePas(instr), 0xff);
    memory->memFlags |= 0x100;
    Tuple *dst = instr->dst;
    Tuple *result;
    if (dst && !IsKind(dst, 0xb) && !wantsBit) {
        if (!(tlsContext.module->flags_398_u8 & 0x20) && !NoPrefetch.value && prefetch) {
            Tuple *fetch = Tuple::MakeInstr(0x1dc, g_103fa5dc, Tuple::InsertBefore, instr);
            Tuple::AppendSrc(fetch, SzoRetypeLeaf(Tuple::Copy(memory, MEMPOOL_0), g_103fa5dc, 0));
        }
        Tuple *old = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type),
                                    RegGetSubReg(tlsContext.registers + 1, type.Size() * 8, 0));
        result = Tuple::MakeUnary(0x13b, type, old, memory, Tuple::InsertBefore, instr);
        Tuple *label = Tuple::MakeLabel(newlabel());
        label->label->flags_47 |= 4;
        Tuple::InsertBefore(instr, label);
        Tuple *changed = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, changed, old, Tuple::InsertBefore, instr);
        Tuple::MakeBinary(opcode, type, changed, changed, value, Tuple::InsertBefore, instr);
        Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
        flags->reg = tlsContext.registers + 0x161;
        unsigned long exchangeOpcode = tlsContext.module->flags_398_u8 & 0x20 ? 0x54 : 0x121;
        Tuple *exchange = Tuple::MakeTernary(exchangeOpcode, type, memory,
                                             Tuple::Copy(memory, MEMPOOL_0), changed, old, Tuple::InsertBefore, instr);
        Tuple::AppendDst(exchange, old);
        Tuple::AppendDst(exchange, flags);
        flags->sym->def = exchange;
        Tuple::MakeBranch(0xff, 2, label, flags, exchange, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, type, dst, old, Tuple::InsertBefore, instr);
    } else {
        if (!(tlsContext.module->flags_398_u8 & 0x20))
            opcode = lockedOpcode;
        result = Tuple::Volatilize(Tuple::MakeBinary(opcode, type, memory, Tuple::Copy(memory, MEMPOOL_0), value,
                                                     Tuple::InsertBefore, instr), 0);
        if (wantsBit) {
            Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
            flags->reg = tlsContext.registers + 0x161;
            Tuple::AppendDst(result, flags);
            Read_sym(flags)->def = result;
            Tuple *bit = LoMakeTmpVarReg(g_103fa5dc);
            Tuple::MakeUnary(0x27b, g_103fa5dc, bit, flags, Tuple::InsertBefore, instr);
            Tuple::MakeUnary(0x13b, g_103fa5dc, instr->dst, bit, Tuple::InsertBefore, instr);
        }
    }
    return result;
}
