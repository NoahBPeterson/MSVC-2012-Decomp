// The fill operand of a memset: the pattern of a smaller type repeated over a larger one.
#include "block_b211.h"

// TupleType::Size without the cast to unsigned short, called where the code is rarely run.
static unsigned short SizeOf(const TupleType &type) { return type.bits & 0xfff; }

// Doubles the part of the register that is filled.
static __forceinline void Double(Tuple *result, const TupleType &type, Tuple *part, int bits, Tuple *instr)
{
    Tuple::MakeUnary(0x13b, type, part, result, Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x288, type, result, result, Tuple::MakeIntConst(g_103fa5dc, bits), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, type, result, result, part, Tuple::InsertBefore, instr);
}

// @ 0x101ab280 forced 0,1,36,2,3,4,21,35,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20/22,23,24,25,26~,28,29,30,31,27,32,33,34; frame align on; copyprop L12#2 off; reg _type eax; reg _bit eax; reg s888 edx; reg t526 ecx
Tuple *CgiSetupRepeatedPatternForBlockInit(Tuple *fill, TupleType type, Tuple *instr)
{
    const TupleType fillType = fill->type;
    if (SizeOf(fillType) == SizeOf(type))
        return Tuple::Copy(fill, MEMPOOL_0);
    Tuple *result;
    if (fill->kind == KIND_CONST) {
        unsigned __int64 pattern = fill->value;
        if (pattern == 0)
            result = Tuple::MakeIntConst(type, 0);
        else {
            unsigned __int64 bits = SizeOf(fillType) * 8;
            for (unsigned __int64 bit = bits; bit < 64; bit++)
                pattern &= ~(1ui64 << bit);
            unsigned __int64 repeated = 0;
            for (unsigned __int64 shift = 0; shift < SizeOf(type) * 8; shift += bits)
                repeated += pattern << shift;
            result = Tuple::MakeIntConst(type, repeated);
        }
    } else {
        result = LoMakeTmpVarReg(type);
        if (SizeOf(type) * 8 == 64 && SizeOf(fillType) * 8 == 8) {
            result->reg = RegGetSubReg(State()->registers + 1, 64, 0);
            Tuple::MakeUnary(0x160, type, result, LoForceOprToType(Tuple::Copy(fill, MEMPOOL_0), g_103fa5dc, instr),
                             Tuple::InsertBefore, instr);
            Tuple::MakeBinary(0x163, g_103fa5e8, result, Tuple::MakeIntConst(g_103fa5e8, 0x0101010101010101), result,
                              Tuple::InsertBefore, instr);
        } else {
            Tuple::MakeUnary(PpZeroExtendPeepGetOpCode(SizeOf(fill->type)), type, result, fill, Tuple::InsertBefore,
                             instr);
            Tuple *part = LoMakeTmpVarReg(type);
            switch (SizeOf(fillType)) {
            case 1:
                if (SizeOf(type) == 1)
                    return result;
                Double(result, type, part, 8, instr);
                // fall through
            case 2:
                if (SizeOf(type) == 2)
                    return result;
                Double(result, type, part, 16, instr);
                // fall through
            default:
                if (SizeOf(type) == 4)
                    return result;
                Double(result, type, part, 32, instr);
            }
        }
    }
    return result;
}
