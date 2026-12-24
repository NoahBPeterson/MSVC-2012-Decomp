#include "tuple.h"
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *base;
    char field_10[0x10];
    unsigned number;
    int field_24;
    unsigned offset;
};
struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(ud_link)

static __forceinline bool IsRegister(Tuple *operand)
{
    return Read_kind(operand) == KIND_REG && Read_reg(operand) && Read_reg(operand)->kind == 1;
}

static __forceinline unsigned KindMask(unsigned char kind, unsigned mask)
{
    unsigned bits = (1u << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline bool HasDefinition(Tuple *operand)
{
    unsigned char kind = Read_kind(operand);
    if (!KindMask(kind, 6) && !KindMask(kind, 0x60))
        return false;
    if (IsRegister(operand) && (RegAttrib[operand->reg->number] & 4))
        return false;
    return Read_ud_link(operand) != 0;
}

struct MdState {
    char field_0[0x7c];
    tagSYM *reservedReg;
    char field_80[0xe8 - 0x80];
    unsigned flags;
};
extern __declspec(thread) MdState *tls_dccc;
int PpSsaCanRewrite(Tuple *, Tuple *, Tuple *);
int MscIsTupCopy(Tuple *, int);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
void PpSsaTupRemove(Tuple *);

// @ 0x10077f70 open 82% regalloc: the operand checks and the live index in the use walk have different spill slots
int PpSsaTryRemoveMOV(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    Tuple *dst = t->dst;
    if (!IsRegister(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsRegister(src))
        return 0;

    unsigned srcNum = src->reg->base->number;
    unsigned dstNum = dst->reg->base->number;
    unsigned i = 0;
    if (dst->next && dst->next->kind == KIND_REG)
        return 0;
    if ((tls_dccc->flags & 0x4000000) && dst->reg == tls_dccc->reservedReg)
        return 0;

    if (srcNum != dstNum) {
        if (!PpSsaCanRewrite(t, src, dst))
            return 0;
        *out = t;
        return 1;
    }
    if (!MscIsTupCopy(t, 1) || ((src->type.bits ^ dst->type.bits) & 0xfff) ||
        dst->reg->offset != src->reg->offset)
        return 0;
    if (!HasDefinition(src) || !HasDefinition(dst))
        return 0;
    Tuple *def;
    if (!PpSsaFindDef(src, &def))
        return 0;

    unsigned id = (unsigned)dst->field_14 >> 2;
    while (i < tls_114cc[id].count) {
        Tuple *use = tls_114cc[id].list[i].instruction;
        Tuple **link = tls_114cc[id].list[i].link;
        SsaRemoveAllUses(use);
        (*link)->ud_link = def;
        SsaAddAllUses(use);
        // Removing uses may have filled this slot with a different user.
        if (tls_114cc[id].list[i].link == link)
            ++i;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
