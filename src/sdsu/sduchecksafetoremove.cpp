// Whether nothing needs the results of an instruction any more, so it can be removed; one result can be skipped.
#include "symbol.h"
#include "tuple.h"
#include "accessors.h"

// The masks in a local, returned by value, keep the full-width `and`s of this original (docs/codegen.md); HasDefinition
// above gives the `test` that its other users' originals have.
static __forceinline int regKindMaskKept(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10184cf0 forced 0,1,2,11,12,13,15,16,3,4,5,6,7,8,9,14/10
int SduCheckSafeToRemove(Tuple *t, Tuple *skip)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (skip && dst == skip)
            continue;
        unsigned char kind = dst->kind;
        if (kind == 0xb || kind == 0xa)
            continue;
        if (kind != 1)
            return 0;
        if (dst->sym->kind == kind)
            continue;
        if (!skip)
            return 0;
        if (!regKindMaskKept(dst) || !dst->sym->definition)
            return 0;
        if (Tuple::FindUseSym(t, dst->sym, 0)->opcode != 0x577)
            return 0;
    }
    return 1;
}
