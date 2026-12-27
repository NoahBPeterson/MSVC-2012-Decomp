// Eligibility of a store for SSA store combining.
#include "tuple.h"
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x20 - 9];
    unsigned number;
};

extern const unsigned long RegAttrib[];
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;
int PpSsaIsIntConst(Tuple *, __int64 *);
int PpSsaIsMemLeaf(Tuple *, long *);

CHECKED_READ(number)
CHECKED_READ(reg)

static __forceinline unsigned short Size(const TupleType &type)
{
    return type.bits & 0xfff;
}

// Takes the leaf, not its type: with a reference to the type c2 shares the offset 16 with the size limit 16.
static __forceinline bool IsVectorLeaf(Tuple *t)
{
    const TupleType &type = t->type;
    return TupleType::EquivType(type, g_103e7370) ||
           TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) ||
           (type.BaseType() == 0xc && Size(type) <= 16) ||
           (type.BaseType() == 0xd && Size(type) <= 16) ||
           (type.BaseType() == 0xe && Size(type) <= 16);
}

static __forceinline unsigned KindMask(unsigned kind, unsigned mask)
{
    unsigned bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool IsXmm(Tuple *t)
{
    return (Read_number(Read_reg(t)) <= 0x7f && Read_number(Read_reg(t)) >= 0x70) ||
           (Read_number(Read_reg(t)) >= 0x90 && Read_number(Read_reg(t)) <= 0x15f);
}

static __forceinline bool IsBasePtr(Tuple *t)
{
    return KindOf(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == 1 && (RegAttrib[Read_reg(t)->number] & 4);
}

// @ 0x1007e6b0 forced 0,1,2,3,31,32,33,50,51,34,35,48,49,36,37,39,40,41,43,44,45,46,47~,12,13,14,15,17,19,20,21,22,23,24,26,28,29,30~,25,27/4,5,6,7,8,9,10,11,16,18,38~,42; reg _t$1 edi; reg _src$1 esi; reg _dst$1 ebx
int PpSsaIsCandidateStore(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x151: case 0x33c:
        if (!IsVectorLeaf(t->src) || !IsVectorLeaf(t->dst))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (Size(t->type) >= 16)
            return 0;
        break;
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x344: case 0x345:
    case 0x32b:
        break;
    case 0x32a:     // a group of its own: the original compares 0x32a and 0x32b one by one
        break;
    default:
        return 0;
    }

    Tuple *dst = t->dst;
    Tuple *src = t->src;
    if (t->opcode == 0x13b) {
        if (!KindMask(t->type.BaseType(), 0x1e) || Size(t->type) >= 8 || !PpSsaIsIntConst(src, 0))
            return 0;
    } else {
        if (KindOf(src) != KIND_REG || !IsXmm(src))
            return 0;
        if (!KindMask(KindOf(src), 6) && !KindMask(KindOf(src), 0x60))
            return 0;
        if (IsBasePtr(src))
            return 0;
        if (!src->ud_link)
            return 0;
    }
    if (!PpSsaIsMemLeaf(dst, 0))
        return 0;
    return !(dst->operandFlags >> 8 & 1);
}
