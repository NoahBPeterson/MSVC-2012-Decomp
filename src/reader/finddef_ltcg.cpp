// build: ltcg
// RdrFindDefSymFromTheInstr (reader.obj). The whole-program link knows that Tuple::FindDstSym leaves edx (the
// symbol) alone, so the walk passes sym in edx without saving it; the body below is the real FindDstSym
// (tuple/finddstsym.cpp, 0x10069360), which does the same.
#include "tuple.h"
struct tagSYM;
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->base == sym->base && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// @ 0x101e1db0 exact
Tuple *RdrFindDefSymFromTheInstr(Tuple *t, tagSYM *sym)
{
    while (t) {
        if ((t->flags & 1) && Tuple::FindDstSym(t, sym))
            return t;
        t = t->prev;
    }
    return 0;
}
