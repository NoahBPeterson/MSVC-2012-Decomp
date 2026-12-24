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
// @ 0x100e5300 open 95% regalloc: with `counts entry=1000 bi@5.0=0:0:0 bi@17.0=0:0:0 bi@29.0=0:0:0 fill; speed off` the loops keep their test at the top as in the original; what is left is the reload of limit: ours stands on the call path only (before `p = p->next`), the original's after it, where the path of the other tuples passes too. Loop spellings, barriers, accessors, branch weights, spill and prio of limit don't move it
int PpSsaOperandTupleIsLive(Tuple *t, Tuple *other)
{
    unsigned steps = 0;
    Tuple *p = t->next;
    Tuple *limit = CurrentFunction()->graph->last->last->next;
    for (; p != limit; p = p->next) {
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
