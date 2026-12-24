// Moving a copy's destination register into the instruction that computes the copied value.
// build: ltcg
#include "immediates_b263.h"

struct OpeqPair { int dst, src; };              // which destination and source have to be the same operand, from 1
struct LOOPEQS { OpeqPair pairs[2]; };

// What an opcode is; one entry of 11 bytes each.
struct OpcodeInfo { unsigned char noRewrite; char field_1[10]; };

extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern const OpcodeInfo g_10006910[];
extern const TupleType g_103e7370, g_103e736c, g_103e7368;

Tuple *ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
int LoMdGetOpeqPairs(Tuple *, LOOPEQS *);
int PpSsaRewriteByLea(Tuple *);

enum {
    OP_ADD = 3, OP_DEC = 0x75, OP_INC = 0xf7, OP_MOV = 0x13b, OP_MOVZX = 0x161, OP_SUB = 0x29e, OP_SEGOFF = 0x504,
    DOPE_OPEQ = 0x40, DOPE_TWO_SOURCES = 0x800, DOPE_COMMUTES = 0x1000, DOPE_VECTOR = 0x10000000,
    SSA_DEF = 2, KIND_INDIR = 6
};

// The thread's state from where this file's own link puts it on.
struct RewriteState {
    char field_0[0x113f4 - 0xe0];
    tagSYM *regs;                                // 0x113f4: the physical registers
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;                            // 0x114cc: the uses of each SSA definition
};
extern __declspec(thread) RewriteState tls_e0;

// A reference to a register or symbol, or to memory. The two shifts have different types so that they stay two.
static __forceinline int IsLeafKind(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRefKind(unsigned char kind)
{
    int mask = (1ul << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int DopeOf(unsigned op)
{
    __assume(op != 0);
    return (int)Opcode_dope[op];
}
static __forceinline bool Has(unsigned op, __int64 bit)
{
    _ReadWriteBarrier();
    return (Opcode_dope[op] & bit) != 0;
}

// Whether the SSA form knows the definition of an operand that is a register, a symbol or a memory reference.
static __forceinline bool HasDefinition(Tuple *t)
{
    if (IsReg(t) && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!t->def)
        return false;
    return true;
}

static __forceinline void SwapSources(Tuple *instr)
{
    SsaRemoveAllUses(instr);
    Tuple::SwapSrcs(instr);
    SsaAddAllUses(instr);
}

static __forceinline unsigned char LeafKindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned NumberOf(Tuple *t)
{
    return RegOf(t)->number;
}

static __forceinline bool IsXmm(Tuple *src)
{
    return LeafKindOf(NextOf(src)) == 1 && ((NumberOf(NextOf(src)) >= 0x70 && NumberOf(NextOf(src)) <= 0x7f) ||
                                        (NumberOf(NextOf(src)) >= 0x90 && NumberOf(NextOf(src)) <= 0x15f));
}

static __forceinline bool IsSegOff(Tuple *t)
{
    return t->kind == KIND_INDIR && t->opcode == OP_SEGOFF;
}

static __forceinline bool IsSameReg(tagSYM *a, tagSYM *b)
{
    unsigned wanted = b->number;
    return a->number == wanted;
}

// The instruction of an SSA definition.
static __forceinline Tuple *InstrOfDef(Tuple *def)
{
    unsigned kind = def->ssaKind;
    __assume(def != 0);
    return (unsigned char)kind == SSA_DEF ? def->def : 0;
}

// The body tells the caller that ecx keeps the instruction.
__declspec(noinline) void Tuple::SwapSrcs(Tuple *t)
{
    Tuple *first = t->src;
    Tuple *second = first->next;
    Tuple *rest = second->next;
    t->src = second;
    second->next = first;
    first->next = rest;
}

// Whether the value that `use` in `copy` reads can be computed in the register of `dst`; if so, the registers are
// changed, in the whole chain of instructions that read and write one operand.
// @ 0x10078f20 forced 0,2,3,4,5,6,7,8,10,11,12,52,85,86,13,15,16,17,18,19,20,45,47,49,51~,53,58,59,60,61,62,63,70,71,72,78,79,80,81,82,83,84,14,64,65,66,67,68,69,77,50~,73,74,75,76,46,21,22,23,24,26,28,30,31,32,33,34,35,36,37,38,40,41,42,43,44,27,9/1,54,55,56,57,25,29,39,48; speed off; frame align pad; cse L3#1 off; cse L3#2 off; reg _wanted$1 eax; reg _second$1 edx; reg _other$1 ecx; reg _to$1 ecx; reg _from$1 ecx; reg _first$1 ecx; reg _index$1 eax; reg _reg$1#4 edx; spill _number$1#3; reg t1088 eax; reg t1068 ecx; reg t1105 edx; reg t1069 edx; reg t1098#1 ecx; order 26 3 < 9 < 6 < 10 < 11 < 7 < 4
int PpSsaCanRewrite(Tuple *copy, Tuple *use, Tuple *dst)
{
    unsigned char kind = use->kind;
    if (!IsLeafKind(kind) && !IsMemRefKind(kind))
        return 0;
    if (!HasDefinition(use))
        return 0;
    Tuple *def = use->def;
    Tuple *instr = InstrOfDef(def);
    if (!instr)
        return 0;
    TupleType &type = def->type;
    unsigned short size = type.Size();
    if (size < use->type.Size())
        return 0;
    if (instr->symbol != copy->symbol)
        return 0;

    unsigned number = dst->reg->base->number;
    tagSYM *reg = RegGetSubReg(&tls_e0.regs[number], ((unsigned short)type.bits & 0xfff) * 8, 0);
    if (IsSameReg(def->reg, reg))
        return 1;

    unsigned op = instr->opcode;
    if (!op || op >= 0x4f5)
        return 0;
    if (tls_e0.uses[def->ssa].count != 1)
        return 0;

    int commutes = (int)DopeOf(op) & DOPE_COMMUTES;
    if (!Has(op, DOPE_OPEQ)) {
        if (g_10006910[op].noRewrite)
            return 0;
        if (Has(op, DOPE_VECTOR)) {
            if (!(TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))) {
            if (type.Base() == 0xc && size <= 16)
                return 0;
            if (type.Base() == 0xd && size <= 16)
                return 0;
            if (type.Base() == 0xe && size <= 16)
                return 0;
            if (Has(op, DOPE_TWO_SOURCES) && Opcode_oprnum[op] == 2) {
                Tuple *src = instr->src;
                if (NextOf(src) && IsXmm(src) &&
                    (IsLeafKind(LeafKindOf(NextOf(src))) || IsMemRefKind(LeafKindOf(NextOf(src)))) &&
                    HasDefinition(NextOf(src)))
                    return 0;
            }
            } else {
                return 0;
            }
        }
        switch (op) {
        case OP_MOV:
        case OP_MOVZX: {
            Tuple *to = instr->dst;
            if (IsSegOff(to))
                return 0;
            Tuple *from = instr->src;
            if (IsSegOff(from))
                return 0;
        }
        }
        if (ItfUseOrDefInRange(instr->next, copy->prev, dst))
            return 0;
    } else {
        LOOPEQS opeq;
        int count = LoMdGetOpeqPairs(instr, &opeq);
        int place;
        switch (count) {
        case 2:
            if (def == instr->dst->next) {
                if (opeq.pairs[1].dst != 2)
                    return 0;
                place = opeq.pairs[1].src;
                break;
            }
        case 1:
            if (def != instr->dst)
                return 0;
            place = opeq.pairs[0].src;
            break;
        default:
            return 0;
        }
        Tuple *first = instr->src;
        Tuple *leaf = first;
        while (--place > 0)
            leaf = leaf->next;

        Tuple *second;
        if (commutes && (second = first->next, IsReg(second)) && reg->number == second->reg->number) {
            if (ItfUseOrDefInRange(instr->next, copy->prev, dst))
                return 0;
            SwapSources(instr);
        } else {
            if (ItfUseOrDefInRange(instr, copy->prev, dst))
                return 0;
            if (!PpSsaCanRewrite(instr, leaf, dst)) {
                Tuple *head;
                Tuple *other;
                if (commutes && (head = instr->src, other = head->next, IsReg(other)) && PpSsaCanRewrite(instr, other, dst)) {
                    SwapSources(instr);
                } else {
                    if (op != OP_SUB && op != OP_ADD && op != OP_INC && op != OP_DEC)
                        return 0;
                    if (!PpSsaRewriteByLea(instr))
                        return 0;
                    unsigned index = dst->reg->base->number;
                    number = index;
                    reg = RegGetSubReg(&tls_e0.regs[index], ((unsigned short)type.bits & 0xfff) * 8, 0);
                }
            }
        }
    }
    def->reg = reg;
    use->reg = RegGetSubReg(&tls_e0.regs[number], ((unsigned short)use->type.bits & 0xfff) * 8, 0);
    return 1;
}
