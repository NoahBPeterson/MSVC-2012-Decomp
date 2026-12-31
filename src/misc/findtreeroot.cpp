#include "tuple.h"
struct tagSYM;
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};

// Follows single uses up to the instruction that is the root of the expression.
// @ 0x10181840 exact
Tuple *FindTreeRoot(Tuple *t)
{
    Tuple *leaf;
    while (t) {
        Tuple *d = t->dst;
        if (!d || d->next || !((1 << d->kind) & 6) || !d->sym->def)
            break;
        Tuple *use = Tuple::FindUse(t, &leaf);
        if (!use)
            break;
        t = use;
    }
    return t;
}
