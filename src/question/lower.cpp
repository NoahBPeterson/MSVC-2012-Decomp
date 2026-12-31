// build: ltcg
#include "symbol.h"
#include "tuple.h"
void LoMakeCmpAdjacent(Tuple *, Tuple *);
typedef Tuple *(*Pattern)(Tuple *, unsigned *, int);
extern Pattern const g_100060c4[3]; // SBB, SETcc and CMOV

// The linked Remove does not use its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10046840 forced 0,1,3,4,2; frame align pad
Tuple *QuestionLower(Tuple *t)
{
    LoMakeCmpAdjacent(t, t->src->sym->definition);
    unsigned bestCost = 500;
    int best = -1;
    for (unsigned i = 0; i < 3; ++i) {
        unsigned cost;
        g_100060c4[i](t, &cost, 0);
        if (cost < bestCost) {
            best = i;
            bestCost = cost;
        }
    }
    Tuple *result = g_100060c4[best](t, &bestCost, 1);
    Tuple::Remove(t, 0);
    return result;
}
