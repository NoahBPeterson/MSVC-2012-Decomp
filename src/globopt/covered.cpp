// Whether a use's side effects cover those of an expression.
#include "tuple.h"
struct tagSYM {
    char pad_0[0x18];
    void *field_18;
};


// @ 0x1019b170 forced 0,2,4,5,6,7,8,9,10,11,1,3
unsigned char __fastcall GoptCoveredBySideEffect(Tuple *t, Tuple *u)
{
    unsigned char result = Tuple::QuerySideEffectHelper(u, 1);
    // What the instruction itself does: its operands are taken off for the query; kind 0xe keeps its
    // first one, kind 0x12 keeps all.
    if (t->kind == 0xe) {
        Tuple *saved = t->src->next;
        t->src->next = 0;
        result |= Tuple::QuerySideEffectHelper(t, 1);
        t->src->next = saved;
    } else if (t->kind == 0x12) {
        result |= Tuple::QuerySideEffectHelper(t, 1);
    } else {
        Tuple *saved = t->src;
        t->src = 0;
        result |= Tuple::QuerySideEffectHelper(t, 1);
        t->src = saved;
    }
    Tuple *dst = t->dst;
    if (dst && ((1 << dst->kind) & 6) && dst->sym->field_18) {
        Tuple *use;
        Tuple *user = Tuple::FindUse(t, &use);
        if (user)
            result |= GoptCoveredBySideEffect(user, use);
    }
    return result;
}
