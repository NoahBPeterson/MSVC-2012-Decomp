// More intrinsic expansions: control-register access, segment limits, and masks.
#include "fleet/decls_s032.h"
#include "accessors.h"
#include "context.h"

enum { REG_FLAGS = 0x161 };     // the machine register of the flags, for MakePhysReg

CHECKED_READ(field_22)

extern unsigned g_103fa5bc , g_103fa5d8, g_103fa5e4;
extern TupleType g_103fa5dc;

// @ 0x1024a350 forced conv ?MakePhysRegTmpReg@Tuple@@SIPAV1@KVTupleType@@@Z dead=0
Tuple *CgiExpandXtest(Tuple *instr, Tuple **args)
{
    if (instr->dst == 0)
        return instr->next;
    Tuple *reg = Tuple::MakePhysRegTmpReg(REG_FLAGS, g_103fa608);
    Tuple *t = Tuple::MakeInstrNoSrc(0x4f4, g_103fa608, reg, Tuple::InsertBefore, instr);
    // The new instruction is recorded on the temporary register's symbol.
    *(void **)((char *)reg->field_24 + 0x18) = t;
    return Tuple::MakeUnary(0x27b, g_103fa5dc, instr->dst, reg, Tuple::InsertBefore, instr);
}

// @ 0x1024ec20 exact
Tuple *CgiSegmentLimit(Tuple *instr, Tuple **args)
{
    Tuple *tmp = LoMakeTmpVarReg(args[0]->type);
    Tuple::MakeUnary(0x13b, tmp->type, tmp, args[0], Tuple::InsertBefore, instr);
    Tuple *dst = instr->dst;
    TupleType type = instr->type;
    // The destination defaults to the temporary when the instruction has none.
    if (dst == 0)
        dst = tmp;
    Tuple *t = Tuple::MakeUnary(0x12c, type, dst, tmp, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, g_103fa608));
    return t;
}

// @ 0x1024ee90 exact
Tuple *CgiSimpleIntrinsicMemoryBarrier(Tuple *instr, TupleType type, unsigned long opcode)
{
    Tuple *t = Tuple::MakeInstr(opcode, type, Tuple::InsertBefore, instr);
    if (tlsContext.optimizing != 0 && FWvmSafe.value == 0) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
        Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    }
    return t;
}
