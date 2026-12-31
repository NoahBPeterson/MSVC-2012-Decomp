// build: ltcg
// Searching a range of instructions for one that uses or defines a symbol.
#include "tuple.h"
struct tagSYM;
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

// The original was linked knowing that FindSrcSym leaves edx alone (its own file: tuple/findsrcsym.cpp).
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// The first instruction from t up to end that reads or writes the symbol of symTuple.
// @ 0x101a6330 forced 0,5,6,1,2,3,4,8,9,7
Tuple *LoptUseOrDefInRange(Tuple *t, Tuple *end, Tuple *symTuple)
{
    tagSYM *sym = symTuple->sym;
    Tuple *stop = end->next;
    for (Tuple *s = t; s != stop; s = s->next) {
        if (s->flags & 1) {
            if (Tuple::FindSrcSym(s, sym))
                return s;
            if (Tuple::FindDstSym(s, sym))
                return s;
        }
    }
    return 0;
}
