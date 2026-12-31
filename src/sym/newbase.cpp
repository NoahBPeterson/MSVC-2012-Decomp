#include "symbol.h"

// Makes `base` the root of a chain of equivalent symbols.
// @ 0x1019de60 forced 0,1,3,4,5,2
void SymNewBaseEquiv(tagSYM *base, tagSYM *old, tagSYM *last)
{
    if (last == old) {
        base->nextEquiv = old;
    } else {
        last->nextEquiv = old;
        base->nextEquiv = old->nextEquiv;
        old->nextEquiv = 0;
    }
    base->root = base;
    tagSYM *s = base;
    do {
        s->root = base;
        s = s->nextEquiv;
    } while (s);
}
