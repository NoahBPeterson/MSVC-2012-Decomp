#include "symbol.h"
#include "tuple.h"

// The first source operand that shares storage with a symbol.
// @ 0x10060880 forced 0,7,1,2,3,6,4,5,8
Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base_p == sym->base_p && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}
