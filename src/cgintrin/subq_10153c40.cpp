// Lowers a locked exchange-and-add of a constant.
#include "accessors.h"
#include "expand.h"
#include "context.h"

struct tagMOD {
    char field_0[0x398];
    unsigned char field_398;                       // 0x20: prefer ADD to INC
};

CHECKED_READ(kind)

// @ 0x10153c40 forced 0,1,2,4,5,7,8,6,3; frame align on; spill _xadd; reg s371 al
Tuple *CgiLockXchgAddConst(int addend, Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *constant = Tuple::MakeIntConst(type, addend);
    Tuple *address = args[0];
    Tuple *base = LoMakeTmpVarReg(address->type);
    Tuple::MakeUnary(0x13b, address->type, base, address, Tuple::InsertBefore, instr);
    Tuple *memory = Tuple::MakeIndir(0x4fe, type, 0, 0, base, 0, tlsContext.optimizing && !FWvmSafe.value ? MscGetSrcPasIndex(instr) : 0, 0xff);
    memory->memFlags |= 0x100;
    Tuple *dst = instr->dst;
    if (!dst || Read_kind(dst) == KIND_SYMSET) {
        unsigned long opcode = (tlsContext.module->field_398 & 0x20) ? 3 : 0x11f;
        return Tuple::Volatilize(Tuple::MakeBinary(opcode, type, memory, Tuple::Copy(memory, MEMPOOL_0), constant,
                                                   Tuple::InsertBefore, instr), 0);
    }
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, result, constant, Tuple::InsertBefore, instr);
    unsigned long opcode = (tlsContext.module->field_398 & 0x20) ? 0x2b2 : 0x126;
    Tuple *xadd = Tuple::Volatilize(Tuple::MakeBinary(opcode, type, memory, Tuple::Copy(memory, MEMPOOL_0), result,
                                                      Tuple::InsertBefore, instr), 0);
    Tuple::AppendDst(xadd, result);
    Tuple::MakeBinary(3, type, result, result, constant, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
    return xadd;
}
