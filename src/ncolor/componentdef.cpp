// build: ltcg
// Move the definition of one component ahead of a group of tuples, following the source chain of copies.
#include "tuple.h"
struct tagSYM {
    char field_0[0xc];
    tagSYM *root;
    char field_10[0x14];
    int size, offset;
};


enum { };

// In the original this callee is in the same link unit, so the compiler knows it leaves edx alone.
Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    for (Tuple *p = t->dst; p; p = p->next) {
        if (!((1u << p->kind) & 6))
            continue;
        tagSYM *dst = p->sym;
        if (dst->root == sym->root &&
            (dst == sym || (dst->offset < sym->size + sym->offset &&
                            sym->offset < dst->size + dst->offset)))
            return p;
    }
    return 0;
}

// @ 0x100c6520 forced 0,4,5,1,2,6,8,12,13,9,11,3,7,10; copyprop L4#2 off
void NColMoveComponentDef(tagSYM *sym, Tuple *first, Tuple *last)
{
    Tuple *t = first;
    for (;;) {
        if (t == last->next)
            return;
        if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindDstSym(t, sym))
            break;
        t = t->next;
    }
    if (t != first)
        Tuple::MoveBefore(first, t);
    for (Tuple *s = t->src; s; s = s->next) {
        if (s->kind == KIND_REG)
            NColMoveComponentDef(s->sym, t, last);
    }
}
