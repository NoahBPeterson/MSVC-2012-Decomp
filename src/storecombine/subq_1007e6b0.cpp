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
extern TupleType g_103e7370, g_103e736c, g_103e7368;
int PpSsaIsIntConst(Tuple *, __int64 *);
int PpSsaIsMemLeaf(Tuple *, long *);

CHECKED_READ(kind)
CHECKED_READ(reg)

static __forceinline unsigned short Size(const TupleType &type)
{
    return type.bits & 0xfff;
}

static __forceinline bool IsVectorLeaf(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e7370) ||
           TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) ||
           (type.BaseType() == 0xc && Size(type) <= 16) ||
           (type.BaseType() == 0xd && Size(type) <= 16) ||
           (type.BaseType() == 0xe && Size(type) <= 16);
}

static __forceinline unsigned KindMask(unsigned kind, unsigned mask)
{
    unsigned bits = (1u << (kind & 31)) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline bool HasDefinition(Tuple *src)
{
    unsigned kind = Read_kind(src);
    if (!KindMask(kind, 6) && !KindMask(kind, 0x60))
        return false;
    if (kind == KIND_REG && Read_reg(src) && src->reg->kind == 1 &&
        (RegAttrib[src->reg->number] & 4))
        return false;
    return src->ud_link != 0;
}

// @ 0x1007e6b0 open 83% layout: dispatch and uncommon vector type checks have different block placement
int PpSsaIsCandidateStore(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x151: case 0x33c:
        if (!IsVectorLeaf(t->src->type) || !IsVectorLeaf(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (Size(t->type) >= 16)
            return 0;
        break;
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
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
        if (Read_kind(src) != KIND_REG)
            return 0;
        unsigned reg = src->reg->number;
        if (!((reg >= 0x70 && reg <= 0x7f) || (reg >= 0x90 && reg <= 0x15f)))
            return 0;
        if (!HasDefinition(src))
            return 0;
    }
    return PpSsaIsMemLeaf(dst, 0) && !(dst->operandFlags & 0x100);
}
