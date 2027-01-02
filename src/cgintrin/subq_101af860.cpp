// Makes the machine instructions that copy one element over a whole XMM or YMM register (_mm_set1 and its like).
// The original's TupleType has its constructor and Size out of line, as here: see SizeOf below.
#define TUPLETYPE_SIZE
#define TUPLETYPE_MAKE
#define TUPLETYPE_INIT __declspec(noalias)
#include "block_b211.h"

// The old TupleType::Size: the same bits, as the original had them.
static __forceinline unsigned short SizeOf(const TupleType &t)
{
    return t.bits & 0xfff;
}

extern const int Vex_Opcodes[];                    // the AVX form of an SSE opcode
extern TupleType g_103fa5f4, g_103fa5f8, g_103fa5fc;  // the 32-byte types: float, double, integer

int CgiMMReplicateConstantArg(Tuple *instr, Tuple *result, TupleType, Tuple *element);
unsigned long MapOpcode(unsigned long);

#define IS_YMM(type) \
    (TupleType::EquivType(type, g_103fa5f4) || TupleType::EquivType(type, g_103fa5f8) \
     || TupleType::EquivType(type, g_103fa5fc))

// Whether the type's base is one of the scalar ones. The mask stays a value, not a test.
static __forceinline int IsScalar(Tuple *t)
{
    int mask = (1 << t->type.Base()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101af860 forced 0,49,1,2,4,5,6,8,9,10,12,13,14,38,39,42,43,40,41,15,16,17,18,22/3,7,11,19,20,21,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,44,45,46,47,48; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _result$1 eax; reg _result$1#2 edx
void CgiMMReplicateArg(Tuple *instr, Tuple *result, TupleType type, Tuple *element)
{
    if (CgiMMReplicateConstantArg(instr, result, type, element))
        return;
    TupleType xmm((TyBaseType)type.Base(), 16);
    int size = SizeOf(element->type);
    int elementSize = size;
    if (IsScalar(element) && size < 4) {
        Tuple *wide = LoMakeTmpVarReg(g_103fa5c4);
        unsigned long extend = size == 2 ? 0x15d : 0x15b;
        element = Tuple::MakeUnary(extend, g_103fa5c4, wide, element, Tuple::InsertBefore, instr)->dst;
        size = 4;
    }
    TupleType scalar((TyBaseType)type.Base(), size);
    unsigned long opcode = LoMoveOpcode(scalar);
    if (IS_YMM(type))
        opcode = Vex_Opcodes[opcode];
    Tuple *load = Tuple::MakeUnary(opcode, scalar,
                                   Tuple::ChangeLeafType(Tuple::Copy(result->dst, MEMPOOL_0), scalar), element,
                                   Tuple::InsertBefore, instr);
    Tuple *part = Tuple::ChangeLeafType(Tuple::Copy(load->dst, MEMPOOL_0), xmm);
    if (IS_YMM(type)) {
        // The upper half gets a copy of the lower one.
        Tuple::MakeTernary(0x315, type, result->dst, result->dst, part, Tuple::MakeIntConst(g_103fa5c4, 1),
                           Tuple::InsertAfter, instr);
        instr->type = xmm;
    }
    unsigned char fast;
    switch (elementSize) {
    case 1:
        fast = State()->module->fastUnaligned;
        if (fast || IS_YMM(type)) {
            element = LoMakeTmpVarReg(type);
            Tuple::MakeInstrNoSrc(0x111, type, element, Tuple::InsertBefore, instr);
            instr->opcode = MapOpcode(IS_YMM(type) ? 0x3aa : 0x239);
            Tuple::AppendSrc(instr, part);
            Tuple::AppendSrc(instr, element);
            Tuple::AppendDst(instr, part);
            Tuple::ChangeLeafType(instr->src->next, xmm);
            return;
        }
        part = Tuple::MakeBinary(0x1f9, xmm, part, part, part, Tuple::InsertBefore, instr)->dst;
        // fall through
    case 2:
        part = Tuple::MakeBinary(IS_YMM(type) ? 0x3cb : 0x1fc, xmm, part, part, part, Tuple::InsertBefore, instr)->dst;
        // fall through
    case 4:
        Tuple::AppendDst(instr, part);
        Tuple::AppendSrc(instr, part);
        if (TupleType::EquivType(type, g_103fa5f4) || ((type.bits & 0x1f000) == 0xc000 && SizeOf(type) <= 16))
            Tuple::AppendSrc(instr, part);
        Tuple::AppendSrc(instr, Tuple::MakeIntConst(g_103fa5c4, 0));
        return;
    default:
        if (State()->module->fastUnaligned || IS_YMM(type)) {
            bool isYmmDouble = TupleType::EquivType(type, g_103fa5f8);
            if (isYmmDouble || ((type.bits & 0x1f000) == 0xd000 && SizeOf(type) <= 16)) {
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
