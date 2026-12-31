// Steps past the symbol's own leaf in the sum that gives an induction variable its step.
#include "tuple.h"
struct tagHASH {
    char field_0[0xc];
    Tuple *tup;
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    tagHASH *hash;
};
// Says whether the leaf is a symbol or a register, and gives its symbol when it is.
static __forceinline int GetSym(Tuple *t, tagSYM **sym)
{
    int kinds = 1 << t->kind & 6;
    if (kinds)
        *sym = t->sym;
    return kinds;
}
// @ 0x1015b3d0 exact
Tuple *LoptTupConstK(tagSYM *a, tagSYM *b)
{
    Tuple *t = a->hash->tup;
    tagSYM *sym;
    if (GetSym(t, &sym) && sym == b)
        t = t->next;
    return t;
}

