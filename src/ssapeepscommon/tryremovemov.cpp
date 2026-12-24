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

CHECKED_READ(next)
CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(ud_link)

static __forceinline bool IsRegister(Tuple *operand)
{
    return Read_kind(operand) == KIND_REG && Read_reg(operand) && Read_reg(operand)->kind == 1;
}

static __forceinline int IsRegClass(unsigned char k) { int r = (1u << k) & 6; __assume(r >= 0); return r; }
static __forceinline int IsMemRef(unsigned char k) { int r = (1ul << k) & 0x60; __assume(r >= 0); return r; }

static __forceinline bool HasDefinition(Tuple *operand)
{
    unsigned char kind = operand->kind;
    if (!IsRegClass(kind) && !IsMemRef(operand->kind))
        return false;
    if (kind == KIND_REG && Read_reg(operand) && Read_reg(operand)->kind == 1 && (RegAttrib[operand->reg->number] & 4))
        return false;
    if (!operand->ud_link)
        return false;
    return true;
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

// @ 0x10077f70 open 88% regalloc: with t, dst, src, id and out, the padding, five cse sites and two swaps forced, only this is left: the zero of i is in eax for its store and for the test of dst->next (`and [ebp-8], 0` and `cmp [esi+4], 0` here), the flags word pointer is in eax (edx here), and the block order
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
    unsigned dstNum = Read_reg(dst)->base->number;
    unsigned i = 0;
    if (Read_next(dst) && Read_kind(Read_next(dst)) == KIND_REG)
        return 0;
    if ((tls_dccc->flags & 0x4000000) && Read_reg(dst) == tls_dccc->reservedReg)
        return 0;

    if (srcNum != dstNum) {
        if (!PpSsaCanRewrite(t, src, dst))
            return 0;
        *out = t;
        return 1;
    }
    if (!MscIsTupCopy(t, 1) || (((unsigned short)src->type.bits ^ (unsigned short)dst->type.bits) & 0xfff) ||
        Read_reg(dst)->offset != Read_reg(src)->offset)
        return 0;
    if (!HasDefinition(src) || !HasDefinition(dst))
        return 0;
    Tuple *def;
    if (!PpSsaFindDef(src, &def))
        return 0;

    unsigned id = (unsigned)dst->field_14 >> 2;
    for (; i < tls_114cc[id].count; ) {
        SsaUse *uses = tls_114cc[id].list;
        Tuple *use = uses[i].instruction;
        Tuple **link = uses[i].link;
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
