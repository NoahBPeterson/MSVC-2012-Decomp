// Walk from a tuple's destination symbol to the top of its expression tree.
#include "tuple.h"
#include "symbol.h"

// Testing the mask in a local before returning it keeps the full-width `and eax, 6`.
static __forceinline int IsSymRef(tagSYM *sym)
{
    int isRef = (1 << sym->kind_c) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

// @ 0x1009bd00 exact
Tuple *__fastcall GoptFindTreeTop(Tuple *t)
{
    tagSYM *sym = (tagSYM *)t->dst;
    if (sym && IsSymRef(sym) && sym->field_24_sym->field_18_p) {
        Tuple *use;
        // Re-read the field through t->dst rather than reuse sym: keeping the two loads
        // distinct gives the original's second load of field_24 for the call.
        Tuple *found = Tuple::FindUseSym(t, ((tagSYM *)t->dst)->field_24_sym, &use);
        if (found)
            t = GoptFindTreeTop(found);
    }
    return t;
}
