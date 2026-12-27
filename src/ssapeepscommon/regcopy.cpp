// build: ltcg
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *equiv;                  // 0x0c
    char field_10[0x10];
    unsigned number, size;          // 0x20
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
struct ThreadState {                // starts at 0xc0 in the link
    char field_c0[0xdccc - 0xc0];
    MdState *mdState;               // 0xdccc
    char field_dcd0[0x114cc - 0xdcd0];
    SsaDefUses *defUses;            // 0x114cc
};
extern __declspec(thread) ThreadState tls_c0;
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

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

static __forceinline SsaDefUses *UsesOf(unsigned id) { SsaDefUses *u = tls_c0.defUses; __assume(u != 0); return u + id; }
static __forceinline SsaUse *ListOf(unsigned id) { SsaUse *list = UsesOf(id)->list; __assume(list != 0); return list; }
static __forceinline Tuple **LinkAt(unsigned id, unsigned i) { return ListOf(id)[i].link; }
static __forceinline Tuple *UseAt(unsigned id, unsigned i) { return ListOf(id)[i].instruction; }

// @ 0x10074ed0 forced 0,2,4,5,6,7,8,9,10,11,12,14,16,18,20,21,22,23,25,27,29,31,32,33,34,35,36,37,38,39,40,41,43,45,46,47,48,51,52,44,42,24,30,49,50,13,19,15,1,28,17,26/3; conv ?MdmCanReplaceOperandWithReg@@YIHPAVTuple@@0PAUtagSYM@@@Z dead=2; frame align pad; cse L12#1 off; cse L11#1 off; cse L5#5 off; reg t668 ecx; reg _link$1#3 ecx; reg _link$1#4 ecx; reg _link$1#5 ecx; swap 125; swap 156
int PpSsaRegCopy(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (dst->next)
        return 0;
    if ((tls_c0.mdState->flags & 0x4000000) && dst->reg == tls_c0.mdState->reservedReg)
        return 0;

    unsigned id = (unsigned)dst->field_14 >> 2;
    int changed = 0;
    for (unsigned i = 0; i < tls_c0.defUses[id].count; ) {
        Tuple **link = LinkAt(id, i);
        Tuple *use = UseAt(id, i);
        Tuple *operand = *link;
        if (operand->kind == KIND_REG && operand->reg && operand->reg->kind == 1) {
            const TupleType &a = operand->type;
            int useClass = a.bits == g_103e7370.bits || a.bits == g_103e736c.bits ||
                a.bits == g_103e7368.bits || IsSmallVector(a);
            const TupleType &b = t->src->get_tupleType();
            int srcClass = TupleType::EquivType(b, g_103e7370) ||
                TupleType::EquivType(b, g_103e736c) || TupleType::EquivType(b, g_103e7368) ||
                IsSmallVector(b);
            unsigned op;
            if (useClass == srcClass && (op = use->opcode) != 0x529 && op != 0x577 && op != 0x52a &&
                op != 0x53f && op != 0x540) {
                unsigned short bits = (unsigned short)(*link)->type.bits;
                if (MscCanResizeRegisterToSize(t->src->reg, bits & 0xfff) &&
                    MdmCanReplaceOperandWithReg(use, *link, t->src->reg) && (unsigned short)(bits & 0xfff) <= Size(t->dst->type)) {
                    Tuple *src = t->src;
                    if (!PpDstUse(src, t) &&
                        (PpSsaMdRegCopySubstWorthIt(use, *link, src) || tls_c0.defUses[id].count <= 1) &&
                        PpCanPropagateForward(src, t, use)) {
                        PpSsaTupReplaceSrc(use, *link, t->src);
                        changed = 1;
                        *out = ((tagBLOCK *)t->field_2c)->last;
                    }
                }
            }
        }
        // Substitution can put a different user in the same slot.
        if (LinkAt(id, i) == link)
            ++i;
    }
    if (!tls_c0.defUses[id].count && PpSsaMdCanDelete(t)) {
        *out = t->next;
        PpSsaTupRemove(t);
        changed = 1;
    }
    return changed;
}

// The body of misc.obj's function: its caller relies on ecx, which it leaves alone.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline bool AtMost(unsigned reg, unsigned limit)
{
    // Keep the lower and upper bounds as separate comparisons.
    _ReadWriteBarrier();
    return reg <= limit;
}

int MscCanResizeRegisterToSize(tagSYM *sym, unsigned size)
{
    unsigned reg = sym->equiv->number;
    if (sym->size == size)
        return 1;
    if (reg >= 0x68 && AtMost(reg, 0x6f))
        return 0;
    if (reg >= 0x90 && AtMost(reg, 0x15f))
        return 0;
    if (reg >= 0x140 && AtMost(reg, 0x15f))
        return size == 8 || size == 4;
    switch (size) {
    case 1:
        return (reg <= 4 && reg >= 1) || (reg >= 0x11 && AtMost(reg, 0x14)) ||
               (reg >= 0x21 && AtMost(reg, 0x24));
    case 2:
        return 1;
    case 4:
        return 1;
    case 8:
        return 1;
    }
    return 0;
}
