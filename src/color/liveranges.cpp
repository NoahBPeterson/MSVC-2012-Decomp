// Tests on live ranges of symbols and tuples.
#include "color.h"

// @ 0x101bad10 exact
int __fastcall NoOverlappingEnregisterableSyms(tagSYM *sym)
{
    for (tagINTERF *p = (tagINTERF *)sym->interf; p; p = p->next) {
        if (p == (tagINTERF *)sym)
            continue;
        int end = sym->offset_24 + sym->offset;
        if (p->field_28 >= end)
            continue;
        int pend = p->field_24 + p->field_28;
        if (sym->offset >= pend)
            continue;
        if (((TupleType *)p)->CanEnreg())
            return 0;
    }
    return 1;
}

// Is the physical register defined by this use used again later?
// @ 0x101bd110 exact
int __fastcall UsedAgainPhysreg(Tuple *t)
{
    tagSYM *s = t->sym28;
    if (s->kind == 2)
        s = s->phys;
    void *cls = s->interf;
    for (Tuple *p = t->next; p; p = p->next) {
        if (p->kind != 1)
            continue;
        tagSYM *u = p->sym28;
        if (u->kind == 2) {
            tagSYM *bound = u->phys;
            if (bound) {
                if (cls == bound->interf)
                    return 1;
            } else if (cls == u->interf) {
                return 1;
            }
        } else if (cls == u->interf) {
            return 1;
        }
    }
    return 0;
}

// @ 0x101b70b0 exact
int __fastcall CanRecalc(Tuple *t)
{
    if (t->opcode == 0x518)
        return 0;
    if (t->dst->next)
        return 0;
    if (Tuple::QuerySideEffectDst(t->dst))
        return 0;
    for (Tuple *s = t->src; s; s = s->next) {
        if (Tuple::QuerySideEffectHelper(s, 1))
            return 0;
        if (s->kind == 1) {
            tagSYM *sym = s->sym28;
            if (sym->kind != 2)
                return 0;
            if ((unsigned long)s->field_1c & 0x4000)
                return 0;
            if (sym->flags & 0x10)
                return 0;
        }
    }
    return 1;
}
