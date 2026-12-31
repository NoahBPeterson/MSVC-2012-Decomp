// Whether the write that `a` makes to a grouped symbol is safe. The two tuples before it, `b` and the one before `b`,
// must be instructions of the common pattern, the first of the two must match pattern X with `a`, and the destinations
// of `a` and `b` must belong to the same duplicate-spill group.
#include "symbol.h"
#include "tuple.h"

struct tagNCOLDDSSYM;

int NColDdsMatchCommonPattern(Tuple *, Tuple *);
int NColDdsMatchPatternX(Tuple *, Tuple *);

// @ 0x1017af00 forced 0,2,3,4,5,1,8,6,7; frame align pad; cse L17#2 off; reg t183 edx
int NColDdsIsSafeKill(Tuple *a, Tuple *b)
{
    if (!b)
        return 0;
    Tuple *p = b->prev;
    if (!(p->flags & TUPLE_IS_INSTR))
        return 0;
    if (!(b->flags & TUPLE_IS_INSTR))
        return 0;
    if (!NColDdsMatchCommonPattern(p, b))
        return 0;
    if (!NColDdsMatchPatternX(p, a))
        return 0;
    tagSYM *prevDst = b->dst->sym;
    tagSYM *dst = a->dst->sym;
    if (prevDst->defs_38 != dst->defs_38)
        return 0;
    return dst->defs_38 != 0;
}
