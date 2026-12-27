// The two questions asked about a value's recalculation chain.
#include "fleet/tuple_s003.h"
#include "context.h"

// Does the value have a recalculation: a tuple of kind 1 with no fold position and a source?
// @ 0x101a7140 forced 0,1,4,5,6,9,2,3,7,8
int NColHasRecalc(unsigned reg)
{
    for (Tuple *t = tlsContext.tuples[reg]->src; t; t = t->next)
        if (t->kind == 1 && t->field_28 == 0 && t->prev != 0)
            return 1;
    return 0;
}

// Is every recalculation on the chain the easy kind? Kinds 1, 2 and 6 are not.
// @ 0x101a1300 forced 0,4,5,1,6,2,3,7,8
int NColEasyRecalc(unsigned reg)
{
    Tuple *t = tlsContext.tuples[reg]->src;
    while (t) {
        unsigned char kind = t->kind;
        if (((1u << kind) & 6) || kind == 6)
            return 0;
        t = t->next;
    }
    return 1;
}
