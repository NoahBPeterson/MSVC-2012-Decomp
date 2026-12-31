// build: ltcg
// Finding the next use of a symbol.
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

// The next instruction of the block that reads a symbol.
// @ 0x101e74d0 exact
Tuple *Tuple::FindNextUseBB(Tuple *t, tagSYM *sym)
{
    for (Tuple *p = t->next; p; p = p->next) {
        if (p->kind == 0x19)                        // the next block starts
            return 0;
        if ((p->flags & 1) && Tuple::FindSrcSym(p, sym))
            return p;
    }
    return 0;
}
