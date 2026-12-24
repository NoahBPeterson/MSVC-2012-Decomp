// Makes the machine instructions that copy one element over a whole XMM or YMM register (_mm_set1 and its like).
#include "block_b211.h"

extern const int Vex_Opcodes[];                    // the AVX form of an SSE opcode
extern TupleType g_103fa5f4, g_103fa5f8, g_103fa5fc;  // the 32-byte types: float, double, integer

int CgiMMReplicateConstantArg(Tuple *instr, Tuple *result, TupleType, Tuple *element);
unsigned long MapOpcode(unsigned long);

static __forceinline bool IsYmm(const TupleType &type)
{
    return TupleType::EquivType(type, g_103fa5f4) || TupleType::EquivType(type, g_103fa5f8)
        || TupleType::EquivType(type, g_103fa5fc);
}

// Whether the type's base is one of the scalar ones. The mask stays a value, not a test.
static __forceinline int IsScalar(Tuple *t)
{
    int mask = (1 << t->type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101af860 open 87%
void CgiMMReplicateArg(Tuple *instr, Tuple *result, TupleType type, Tuple *element)
{
    if (CgiMMReplicateConstantArg(instr, result, type, element))
        return;
    TupleType xmm(type.BaseType(), 16);
    int elementSize = element->type.Size();
    int size = elementSize;
    if (IsScalar(element) && size < 4) {
        Tuple *wide = LoMakeTmpVarReg(g_103fa5c4);
        element = Tuple::MakeUnary(size == 2 ? 0x15d : 0x15b, g_103fa5c4, wide, element, Tuple::InsertBefore,
                                   instr)->dst;
        size = 4;
    }
    TupleType scalar(type.BaseType(), size);
    unsigned long opcode = LoMoveOpcode(scalar);
    if (IsYmm(type))
        opcode = Vex_Opcodes[opcode];
    Tuple *load = Tuple::MakeUnary(opcode, scalar,
                                   Tuple::ChangeLeafType(Tuple::Copy(result->dst, MEMPOOL_0), scalar), element,
                                   Tuple::InsertBefore, instr);
    Tuple *part = Tuple::ChangeLeafType(Tuple::Copy(load->dst, MEMPOOL_0), xmm);
    if (IsYmm(type)) {
        // The upper half gets a copy of the lower one.
        Tuple::MakeTernary(0x315, type, result->dst, result->dst, part, Tuple::MakeIntConst(g_103fa5c4, 1),
                           Tuple::InsertAfter, instr);
        instr->type = xmm;
    }
    switch (elementSize) {
    case 1:
        if (State()->module->fastUnaligned || IsYmm(type)) {
            element = LoMakeTmpVarReg(type);
            Tuple::MakeInstrNoSrc(0x111, type, element, Tuple::InsertBefore, instr);
            instr->opcode = MapOpcode(IsYmm(type) ? 0x3aa : 0x239);
            Tuple::AppendSrc(instr, part);
            Tuple::AppendSrc(instr, element);
            Tuple::AppendDst(instr, part);
            Tuple::ChangeLeafType(instr->src->next, xmm);
            return;
        }
        part = Tuple::MakeBinary(0x1f9, xmm, part, part, part, Tuple::InsertBefore, instr)->dst;
        // fall through
    case 2:
        part = Tuple::MakeBinary(IsYmm(type) ? 0x3cb : 0x1fc, xmm, part, part, part, Tuple::InsertBefore, instr)->dst;
        // fall through
    case 4:
        Tuple::AppendDst(instr, part);
        Tuple::AppendSrc(instr, part);
        if (TupleType::EquivType(type, g_103fa5f4) || ((type.bits & 0x1f000) == 0xc000 && type.Size() <= 16))
            Tuple::AppendSrc(instr, part);
        Tuple::AppendSrc(instr, Tuple::MakeIntConst(g_103fa5c4, 0));
        return;
    default:
        if (State()->module->fastUnaligned || IsYmm(type)) {
            bool isYmmDouble = TupleType::EquivType(type, g_103fa5f8);
            if (isYmmDouble || ((type.bits & 0x1f000) == 0xd000 && type.Size() <= 16)) {
                instr->opcode = MapOpcode(TupleType::EquivType(type, g_103fa5f4) || isYmmDouble
                                          || TupleType::EquivType(type, g_103fa5fc) ? 0x329 : 0x13f);
                Tuple::AppendDst(instr, part);
                Tuple::AppendSrc(instr, element);
                Tuple::Unlink(load);
                return;
            }
        }
        Tuple::AppendDst(instr, part);
        Tuple::AppendSrc(instr, part);
        Tuple::AppendSrc(instr, part);
        return;
    }
}
