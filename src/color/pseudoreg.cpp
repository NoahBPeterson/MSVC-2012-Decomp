// build: ltcg
// Coloring a short-lived pseudo-register directly into a free physical register.
#include "bitvector.h"
#include "symbol.h"
#include "tuple.h"

extern const BitWord BIT_masks[];

// As in bitvect/sets.cpp: the link sees that the test writes no memory.
__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = bv->head;
    unsigned long first = bit & ~63;
    while (node && node->firstBit < first)
        node = node->next;
    if (!node || node->firstBit != first)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
tagSYM *__fastcall RegGetSubReg(tagSYM *sym, int size, int offset);

__declspec(noinline) Tuple *__fastcall RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next) {
        if (u->kind == 1 && u->reg == sym)
            return u;
    }
    return 0;
}

__declspec(noinline) Tuple *__fastcall RegFindInSrcList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->src; u; u = u->next) {
        if (u->kind == 1 && u->reg == sym)
            return u;
    }
    return 0;
}

// The kind read through a function, and the register through one with an assert on the kind, as in deadbits.cpp.
static __forceinline unsigned char KindOf(Tuple *opr) { return opr->kind; }
static __forceinline tagSYM *RegOf(Tuple *opr)
{
    __assume(opr->kind == 1);
    return opr->reg;
}

// The sizes are read as 16-bit values, as a 12-bit field of an unsigned short would be.
// @ 0x101b6f70 exact
int __fastcall CanColorPseudoreg(Tuple *t, tagSYM *sym, tagSYM *phys)
{
    if (RegFindInDstList(sym, t))
        return 0;

    Tuple *opr;
    Tuple *def = t->src->sym->def;
    while ((opr = RegFindInSrcList(sym, def)) != 0) {
        if (((unsigned short &)opr->type.bits & 0xfff) != ((unsigned short &)def->type.bits & 0xfff))
            return 0;
        def = opr->sym->def;
    }

    for (Tuple *p = def->next; p != t; p = p->next) {
        if (p->flags & 1) {
            for (opr = p->src; opr; opr = opr->next) {
                if (KindOf(opr) == 1 && RegOf(opr)->base == phys)
                    return 0;
            }
            for (opr = p->dst; opr; opr = opr->next) {
                if (KindOf(opr) == 1) {
                    if (RegOf(opr)->base == phys)
                        return 0;
                } else if (KindOf(opr) == 0xa) {
                    if (SbvTestBit(opr->killed, phys->bit))
                        return 0;
                }
            }
        }
    }

    for (opr = t->src; opr; opr = RegFindInSrcList(sym, def)) {
        tagSYM *var = opr->sym;
        opr->reg = RegGetSubReg(phys, (((unsigned short &)opr->type.bits & 0xfff) * 8), var->offset * 8);
        def = var->def;
        Tuple *dst = RegFindInDstList(sym, def);
        dst->reg = RegGetSubReg(phys, (((unsigned short &)dst->type.bits & 0xfff) * 8), dst->sym->offset * 8);
    }
    return 1;
}
