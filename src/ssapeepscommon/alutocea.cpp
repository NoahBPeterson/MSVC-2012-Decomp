#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c: the full register this one is a part of
    char field_10[0x20 - 0x10];
    unsigned number;                // 0x20
    long size, offset;              // 0x24, 0x28
    char field_2c[0x64 - 0x2c];
};

struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
struct Options { char field_0[0x398]; unsigned char flags; };
extern __declspec(thread) Options *tls_850;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) tagSYM *tls_113f4;            // the registers
extern __declspec(thread) SsaDefUses *tls_114cc;        // by SSA definition number
extern const unsigned long RegAttrib[];

enum { REG_FLAGS = 0x161 };

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long MapOpcode(unsigned long opcode);
int PpSsaIsAGUOperationCandidate(Tuple *t);
void PpSsaTupRemoveSrc(Tuple *t, Tuple *src);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *src);

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// Tuple::FindDstRegInterf (src/tuple/register_search.cpp), inlined here in the original.
static __forceinline Tuple *FindDstRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if (p->kind == KIND_REG) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && Overlaps(reg, sym))
                break;
        } else if (p->kind == 10 && SbvTestBit((tagBV *)p->sym, base->number)) {
            break;
        }
    }
    return p;
}

static __forceinline bool IsRegister(Tuple *operand)
{
    return operand->kind == KIND_REG && operand->reg && operand->reg->kind == 1;
}

// Two returns keep the mask as a value (docs/codegen.md, a kind test).
static __forceinline unsigned KindMask(unsigned char kind, unsigned mask)
{
    unsigned bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline bool HasDefinition(Tuple *operand)
{
    if (!KindMask(operand->kind, 6) && !KindMask(operand->kind, 0x60))
        return false;
    if (IsRegister(operand) && (RegAttrib[operand->reg->number] & 4))
        return false;
    return operand->ud_link != 0;
}

static __forceinline unsigned char KindOf(Tuple *operand)
{
    unsigned char kind = operand->kind;
    __assume(operand != 0);
    return kind;
}

// Rewrite an addition, subtraction, increment, decrement or copy whose flags nobody reads as an address computation.
// @ 0x10077c70 open 77%
int PpSsaALUToLea(Tuple *t, Tuple **out)
{
    if ((*(unsigned short *)&t->type & 0xfff) < 4)
        return 0;
    Tuple *flags = FindDstRegInterf(t, &tls_113f4[REG_FLAGS]);
    if (flags) {
        if (tls_114cc[(unsigned)flags->field_14 >> 2].count != 0)
            return 0;
    } else if (t->dst->next) {
        return 0;
    }
    if (!IsRegister(t->dst))
        return 0;
    Tuple *src = t->src;
    if (!IsRegister(src))
        return 0;
    if (t->opcode == 3 && KindOf(src->next) != 7 &&
        !((tls_850->flags & 0x40) && IsRegister(src->next) && HasDefinition(src->next)))
        return 0;
    if (t->opcode == 0x29e && KindOf(src->next) != 7)
        return 0;
    if (!HasDefinition(src))
        return 0;
    if (!PpSsaIsAGUOperationCandidate(t))
        return 0;

    __int64 offset;     // not set for the sum of two registers, which does not use it
    switch (t->opcode) {
    case 3:
        if (KindOf(src->next) == 7) {
            offset = *(__int64 *)&src->next->field_28;
            PpSsaTupRemoveSrc(t, src->next);
        }
        break;
    case 0x75:
        if (!(tls_850->flags & 0x40) && !tls_dd08)
            return 0;
        offset = -1;
        break;
    case 0xf7:
        if (!(tls_850->flags & 0x40) && !tls_dd08)
            return 0;
        offset = 1;
        break;
    case 0x13b:
        if (!IsRegister(src))
            return 0;
        if (t->dst->reg->base == src->reg->base)
            return 0;
        offset = 0;
        break;
    default:
        offset = -*(__int64 *)&src->next->field_28;
        PpSsaTupRemoveSrc(t, src->next);
        break;
    }
    if (t->dst->next)
        Tuple::RemoveDst(t, t->dst->next);
    Tuple *address;
    if (t->src->next) {
        address = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, t->src, t->src->next);
        address->operandFlags &= ~0xf;
        PpSsaTupRemoveSrc(t, t->src->next);
    } else {
        address = Tuple::MakeEa(0x4fe, t->type, 0, (long)offset, t->src, 0);
    }
    PpSsaTupReplaceSrc(t, t->src, address);
    t->opcode = MapOpcode(0x114);
    *out = t->next;
    return 1;
}
