#include "symbol.h"
#include "tuple.h"

// The first result that shares storage with a symbol.
// @ 0x10069360 forced 0,7,1,2,6,3,8,4,5
Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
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
