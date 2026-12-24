#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
};
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;
};
struct MdState {
    char field_0[0x7c];
    tagSYM *reservedReg;
    char field_80[0xe8 - 0x80];
    unsigned flags;
};
struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) MdState *tls_dccc;
extern TupleType g_103e7370, g_103e736c, g_103e7368;

int MscCanResizeRegisterToSize(tagSYM *, unsigned);
int MdmCanReplaceOperandWithReg(Tuple *, Tuple *, tagSYM *);
int PpDstUse(Tuple *, Tuple *);
int PpSsaMdRegCopySubstWorthIt(Tuple *, Tuple *, Tuple *);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
int PpSsaMdCanDelete(Tuple *);
void PpSsaTupRemove(Tuple *);

static __forceinline unsigned short Size(const TupleType &type)
{
    return type.bits & 0xfff;
}

static __forceinline bool IsSmallVector(const TupleType &type)
{
    return (type.BaseType() == 0xc && Size(type) <= 16)
        || (type.BaseType() == 0xd && Size(type) <= 16)
        || (type.BaseType() == 0xe && Size(type) <= 16);
}

// @ 0x10074ed0 open 84% regalloc: the vector class checks share one fewer stack slot, and the use-loop register choices differ
int PpSsaRegCopy(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (dst->next)
        return 0;
    if ((tls_dccc->flags & 0x4000000) && dst->reg == tls_dccc->reservedReg)
        return 0;

    unsigned id = (unsigned)dst->field_14 >> 2;
    int changed = 0;
    for (unsigned i = 0; i < tls_114cc[id].count; ) {
        Tuple **link = tls_114cc[id].list[i].link;
        Tuple *use = tls_114cc[id].list[i].instruction;
        Tuple *operand = *link;
        if (operand->kind == KIND_REG && operand->reg && operand->reg->kind == 1) {
            const TupleType &a = operand->type;
            int useClass = a.bits == g_103e7370.bits || a.bits == g_103e736c.bits ||
                a.bits == g_103e7368.bits || IsSmallVector(a);
            const TupleType &b = t->src->get_tupleType();
            int srcClass = TupleType::EquivType(b, g_103e7370) ||
                TupleType::EquivType(b, g_103e736c) || TupleType::EquivType(b, g_103e7368) ||
                IsSmallVector(b);
            unsigned op = use->opcode;
            if (useClass == srcClass && op != 0x529 && op != 0x577 && op != 0x52a &&
                op != 0x53f && op != 0x540) {
                unsigned short size = Size((*link)->type);
                tagSYM *reg = t->src->reg;
                if (MscCanResizeRegisterToSize(reg, size) &&
                    MdmCanReplaceOperandWithReg(use, *link, reg) && size <= Size(t->dst->type)) {
                    Tuple *src = t->src;
                    if (!PpDstUse(src, t) &&
                        (PpSsaMdRegCopySubstWorthIt(use, *link, src) || tls_114cc[id].count <= 1) &&
                        PpCanPropagateForward(src, t, use)) {
                        PpSsaTupReplaceSrc(use, *link, t->src);
                        changed = 1;
                        *out = ((tagBLOCK *)t->field_2c)->last;
                    }
                }
            }
        }
        // Substitution can put a different user in the same slot.
        if (tls_114cc[id].list[i].link == link)
            ++i;
    }
    if (!tls_114cc[id].count && PpSsaMdCanDelete(t)) {
        *out = t->next;
        PpSsaTupRemove(t);
        changed = 1;
    }
    return changed;
}
