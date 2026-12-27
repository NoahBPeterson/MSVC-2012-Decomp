// build: ltcg
#include "accessors.h"

// Exchanges the two operands of a commutative instruction when only the second one is a machine register.
struct tagSYM {
    char field_0[8];
    unsigned char kind;     // 0x08
    char field_9[0x20 - 9];
    int reg;                // 0x20
};
class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &, const TupleType &);
};
class Tuple {
public:
    int field_0;
    Tuple *next;            // 0x04
    unsigned opcode;        // 0x08
    unsigned char kind;     // 0x0c
    char field_d[3];
    TupleType type;         // 0x10
    int field_14;
    Tuple *prev;            // 0x18: for an operand, its definition
    char field_1c[0x28 - 0x1c];
    tagSYM *reg;            // 0x28
    int field_2c;
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
    static void SwapSrcs(Tuple *);
};
extern const __int64 Opcode_dope[];
extern const unsigned long RegAttrib[];
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;
int MscIsPackedBitwiseOperationForScalar(Tuple *);
void SsaAddAllUses(Tuple *);
void SsaRemoveAllUses(Tuple *);

// The body is that of tuple.obj (src/tuple/splice.cpp): the link has to see which registers it leaves alone.
__declspec(noinline) void Tuple::SwapSrcs(Tuple *t)
{
    Tuple *first = t->src;
    Tuple *second = first->next;
    Tuple *rest = second->next;
    t->src = second;
    second->next = first;
    first->next = rest;
}

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(next)

static __forceinline int IsMachineReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

// Whether SSA form follows the operand: a register or memory, but not a register with a fixed use.
static __forceinline int IsTracked(Tuple *t)
{
    unsigned char kind = Read_kind(t);
    if (!((1 << kind) & 0x66))
        return 0;
    if (kind == 1 && Read_reg(t) && t->reg->kind == 1 && RegAttrib[t->reg->reg] & 4)
        return 0;
    return 1;
}

static __forceinline int IsSmall(const TupleType &type, unsigned base)
{
    return ((type.bits >> 12) & 0x1f) == base && ((unsigned short)type.bits & 0xfff) <= 0x10;
}

// The assertion keeps the offset of the type an addition of its own.
static __forceinline const TupleType &TypeOf(Tuple *t)
{
    const TupleType &type = t->type;
    __assume(t != 0);
    return type;
}

// @ 0x10079530 forced 0,1,2,3,28,29/4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27; frame align pad; reg _dope$1 esi
int PpSsaCanSwapSrcs(Tuple *t, Tuple **which)
{
    if (!t->opcode || t->opcode >= 0x4f5)
        return 0;
    __int64 dope = Opcode_dope[t->opcode];
    if (!(dope & 0x1000) || dope & 0x40 || dope & 0x80000000)
        return 0;
    if (which != &t->src)
        return 0;
    Tuple *first = t->src;
    Tuple *second = first->next;
    if (!IsMachineReg(Read_next(first)) || !IsTracked(second))
        return 0;
    if (!second->prev || first->prev == second->prev)
        return 0;
    if (dope & 0x10000000) {
        const TupleType &type = TypeOf(t->dst);
        if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
            || TupleType::EquivType(type, g_103e7368))
            return 0;
        if (IsSmall(type, 12) || IsSmall(type, 13) || IsSmall(type, 14))
            return 0;
    }
    if (MscIsPackedBitwiseOperationForScalar(t))
        return 0;
    SsaRemoveAllUses(t);
    Tuple::SwapSrcs(t);
    SsaAddAllUses(t);
    return 1;
}
