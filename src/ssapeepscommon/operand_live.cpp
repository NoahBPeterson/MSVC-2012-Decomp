#include "flowblocks.h"

int ItfPartialInterf(Tuple *, Tuple *);
int ItfTotalInterf(Tuple *, Tuple *);
struct ThreadState {
    char field_0[0xdcc4];
    tagFUNC *func;
};
extern __declspec(thread) ThreadState tls_8;

// Keep the per-thread state address distinct from the current function load.
static __forceinline tagFUNC *CurrentFunction()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->func;
}

// A complete overwrite ends the search. Stop conservatively at a block
// boundary, a possible use, or after scanning 31 instructions.
// @ 0x100e5300 forced 0,14,15,1,2,3,6,4,5,7,10,8,9,11,12,13,17,18,16
int PpSsaOperandTupleIsLive(Tuple *t, Tuple *other)
{
    unsigned steps = 0;
    Tuple *p = t->next;
    Tuple *end = CurrentFunction()->graph->last->last->next;
    // Read again on every step, as the original does.
    Tuple *volatile limit = end;
    for (; p != end; p = p->next, end = limit) {
        if (p->kind == KIND_BLOCK)
            break;
        if (!(p->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *q = p->src; q; q = q->next)
            if (ItfPartialInterf(q, other))
                return 1;
        for (Tuple *q = p->dst; q; q = q->next)
            if (ItfTotalInterf(q, other))
                return 0;
        if (++steps > 30)
            break;
    }
    return 1;
}
