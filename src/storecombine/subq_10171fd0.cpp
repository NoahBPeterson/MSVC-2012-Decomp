// Recognize broadcast sources during SSA store combining.
#include "tuple.h"
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *parent;
    char field_10[16];
    unsigned long number;
};

struct RegBank {
    char field_0[0x384c];
    tagSYM *firstXmm;
};
extern __declspec(thread) RegBank *tls_113f4;
extern const unsigned long RegAttrib[];
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(next)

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

static __forceinline bool RegisterPair(Tuple *a)
{
    return Read_kind(a) == KIND_REG && Read_kind(Read_next(a)) == KIND_REG;
}

// The two definition predicates in the original both inspect operand one.
// Only the comparison of the links reads operand two's definition.
static __forceinline bool SameDefinition(Tuple *a)
{
    return RegisterPair(a) && HasDefinition(a) && HasDefinition(a) &&
           a->ud_link == a->next->ud_link;
}

static __forceinline unsigned long XmmIndex(tagSYM *xmm)
{
    return xmm->parent->number - tls_113f4->firstXmm->number;
}

static __forceinline bool SameXmm(Tuple *a)
{
    if (!RegisterPair(a))
        return false;
    tagSYM *left = MscGetCorrespondingXMMRegister(a->reg, 0);
    tagSYM *right = MscGetCorrespondingXMMRegister(a->next->reg, 0);
    return XmmIndex(left) == XmmIndex(right);
}

static __forceinline unsigned __int64 Selector(Tuple *a)
{
    Tuple *imm = a->next->next;
    return ((unsigned __int64)imm->field_2c << 32) | (unsigned)imm->field_28;
}

// @ 0x10171fd0 open 83% layout: shuffle cases and register checks split across hot and cold paths
int PpSsaIsBroadcast(Tuple *t, int width)
{
    switch (width) {
    case 2: case 4: case 8: {
        if (t->opcode != 0x2b5 || (t->type.bits & 0xfff) < 4)
            return 0;
        Tuple *a = t->src;
        return RegisterPair(a) && a->reg->number == a->next->reg->number;
    }
    case 16:
        switch ((unsigned)t->opcode) {
        case 0x13f: case 0x329:
            return 1;
        case 0x1ff: case 0x2b6: case 0x2b7:
            if (SameXmm(t->src))
                return 1;
            break;
        case 0x28c: case 0x3d5: {
            Tuple *a = t->src;
            unsigned __int64 selector = Selector(a) & 3;
            if (SameDefinition(a) && (selector == 0 || selector == 3))
                return 1;
            break;
        }
        case 0x28d: case 0x3d6: {
            Tuple *a = t->src;
            unsigned __int64 selector = Selector(a) & 0xff;
            if (SameDefinition(a) && (selector == 0 || selector == 0x55 ||
                                      selector == 0xaa || selector == 0xff))
                return 1;
            break;
        }
        case 0x2a8: case 0x2aa: case 0x3e4: case 0x3e6:
            if (SameDefinition(t->src))
                return 1;
            break;
        }
        break;
    }

    switch ((unsigned)t->opcode) {
    case 0x2eb: case 0x2ec:
        return 1;
    case 0x315: {
        Tuple *a = t->src;
        if (!SameXmm(a))
            return 0;
        Tuple *imm = a->next->next;
        return imm->kind == 7 && Selector(a) == 1;
    }
    case 0x3cc: case 0x3e8: case 0x3e9: {
        Tuple *a = t->src;
        if (!RegisterPair(a))
            return 0;
        Tuple *b = a->next;
        unsigned long base = tls_113f4->firstXmm->number;
        unsigned long left = MscGetCorrespondingXMMRegister(a->reg, 0)->parent->number - base;
        unsigned long right = MscGetCorrespondingXMMRegister(b->reg, 0)->parent->number - base;
        return left == right;
    }
    }
    return 0;
}
