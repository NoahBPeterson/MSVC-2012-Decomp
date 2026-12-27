// build: ltcg /Ob1
// Resolving a register conflict by spilling one of the two values.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *base;
    char pad_10[0x10];
    unsigned long number;                // 0x20
    int field_24;                        // 0x24
    int offset;
};
struct tagBV { void *head; unsigned char pool; };
enum tagMEMPOOL { Temp = 9 };
void SbvSetBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
tagBV *BvAllocPbv(tagMEMPOOL);
__declspec(noinline) Tuple *RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        if (dst->kind == 1 && dst->reg == sym)
            return dst;
    return 0;
}
Tuple *RegFindPseudoUse(tagSYM *, Tuple *, Tuple **);
tagSYM *RegAssign(Tuple *, Tuple *);
tagSYM *RegGetSubReg(tagSYM *, int, int);
void RegSpill(unsigned long, Tuple *, Tuple *);

// @ 0x101e3b50 forced frame align pad; prio t436 last; reg t421 eax; reg t423 eax; order 11 21 < 23
void __fastcall RegFixConflict(Tuple *t, unsigned long reg)
{
    if (RegFindInDstList(tlsContext.regmap[reg], t)) {
        Tuple *use = t->src;
        for (; use; use = use->next)
            if (use->kind == 1 && use->reg->base->number == reg)
                break;
        use->reg = tlsContext.regmap[reg];
        RegSpill(reg, t, t);

        tagBV *bv = BvAllocPbv(Temp);
        bv->pool = Temp;
        for (Tuple *p = t->src; p; p = p->next)
            if (p->kind == 1 && p->reg->kind == 1)
                SbvSetBit(bv, p->reg->base->number);
        for (Tuple *p = t->dst; p; p = p->next) {
            if (p->kind == 1) {
                if (p->reg->kind == 1)
                    SbvSetBit(bv, p->reg->base->number);
            } else if (p->kind == 0xa) {
                SbvOr(bv, (tagBV *)p->field_24);
            }
        }
        Tuple *prev = t->prev;
        Tuple *set = Tuple::MakeRegSet(bv);
        Tuple::AppendDst(prev, set);
        Tuple *dst = prev->dst;
        tagSYM *assigned = RegAssign(dst, prev);
        SbvFree((tagBV *)set->field_24);
        Tuple::RemoveDst(prev, set);
        dst->reg = RegGetSubReg(assigned, ((unsigned short)dst->type.bits & 0xfff) * 8, dst->sym->offset * 8);
        use->reg = RegGetSubReg(assigned, ((unsigned short)use->type.bits & 0xfff) * 8, use->sym->offset * 8);
        tlsContext.regmap[reg] = 0;
    } else {
        Tuple *found;
        Tuple *use = RegFindPseudoUse(tlsContext.regmap[reg], t->next, &found);
        RegSpill(reg, t, use);
        tlsContext.regmap[reg] = 0;
    }
}
