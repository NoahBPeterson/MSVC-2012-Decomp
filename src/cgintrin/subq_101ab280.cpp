// The fill operand of a memset: the pattern of a smaller type repeated over a larger one.
#include "block_b211.h"

// Doubles the part of the register that is filled.
static __forceinline void Double(Tuple *result, TupleType type, Tuple *part, int bits, Tuple *instr)
{
    Tuple::MakeUnary(0x13b, type, part, result, Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x288, type, result, result, Tuple::MakeIntConst(g_103fa5dc, bits), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, type, result, result, part, Tuple::InsertBefore, instr);
}

// @ 0x101ab280 open 82%
Tuple *CgiSetupRepeatedPatternForBlockInit(Tuple *fill, TupleType type, Tuple *instr)
{
    if (type.Size() == fill->type.Size())
        return Tuple::Copy(fill, MEMPOOL_0);
    if (fill->kind == KIND_CONST) {
        unsigned __int64 pattern = fill->value;
        if (pattern == 0)
            return Tuple::MakeIntConst(type, 0);
        unsigned __int64 bits = fill->type.Size() * 8;
        for (unsigned __int64 bit = bits; bit < 64; bit++)
            pattern &= ~(1ui64 << bit);
        unsigned __int64 repeated = 0;
        unsigned __int64 width = type.Size() * 8;
        for (unsigned __int64 shift = 0; shift < width; shift += bits)
            repeated += pattern << shift;
        return Tuple::MakeIntConst(type, repeated);
    }
    Tuple *result = LoMakeTmpVarReg(type);
    if (type.Size() * 8 == 64 && fill->type.Size() * 8 == 8) {
        result->reg = RegGetSubReg(State()->registers + 1, 64, 0);
        Tuple::MakeUnary(0x160, type, result, LoForceOprToType(Tuple::Copy(fill, MEMPOOL_0), g_103fa5dc, instr),
                         Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x163, g_103fa5e8, result, Tuple::MakeIntConst(g_103fa5e8, 0x0101010101010101), result,
                          Tuple::InsertBefore, instr);
        return result;
    }
    Tuple::MakeUnary(PpZeroExtendPeepGetOpCode(fill->type.Size()), type, result, fill, Tuple::InsertBefore, instr);
    Tuple *part = LoMakeTmpVarReg(type);
    switch (fill->type.Size()) {
    case 1:
        if (type.Size() == 1)
            return result;
        Double(result, type, part, 8, instr);
        // fall through
    case 2:
        if (type.Size() == 2)
            return result;
        Double(result, type, part, 16, instr);
        // fall through
    default:
        if (type.Size() == 4)
            return result;
        Double(result, type, part, 32, instr);
    }
    return result;
}
