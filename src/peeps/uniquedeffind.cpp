// Finding the single definition of a symbol, SSA peepholes.
#include "tuple.h"

struct SymCounts {
    char pad_0[0x40];
    int field_40;
    int field_44;
};

// The first kind test keeps the mask in eax. The later ones only test it.
static inline unsigned LeafMask(Tuple *leaf)
{
    unsigned mask = (1u << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1019f7a0 forced 0,2,3,4,5,6,7,8,12,14,15,9,10,11,13,1
Tuple *__fastcall PpFindUniqueDef(Tuple *t, Tuple *s)
{
    unsigned one = 1;
    if (!LeafMask(s))
        return 0;
    SymCounts *sym = (SymCounts *)s->sym;
    int n = sym->field_40;
    if ((unsigned)(n - 1) > (unsigned)one || n != sym->field_44)
        return 0;
    Tuple *def = Tuple::FindDef(t, s, 0);
    if (!def)
        return 0;
    if (n == 1)
        return def;

    Tuple *dst = t->dst;
    if (dst && ((one << dst->kind) & 6) && dst->sym == (tagSYM *)sym)
        return def;
    Tuple *src = def->src;
    if (src && ((one << src->kind) & 6) && src->sym == (tagSYM *)sym)
        return def;
    return 0;
}
