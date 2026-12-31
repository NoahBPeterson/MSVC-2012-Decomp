// build: ltcg
// RdrFindDefSymFromTheInstr (reader.obj). The whole-program link knows that Tuple::FindDstSym leaves edx (the
// symbol) alone, so the walk passes sym in edx without saving it; the body below is the real FindDstSym
// (tuple/finddstsym.cpp, 0x10069360), which does the same.
#include "symbol.h"
#include "tuple.h"

__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->base_p == sym->base_p && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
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
