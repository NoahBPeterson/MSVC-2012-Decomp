// LurDefPulled (lur.obj): is the definition of this tuple already pulled out of the loop?
// Walks the thread's table of pulled invariant definitions and returns 1 when the tuple's dst defines the same value as
// one of them.
#include "tuple.h"
#include "context.h"

struct LurInvariantEntry {
    Tuple *instr;                // 0x0
    int dup;                     // 0x4
};

// @ 0x101d20a0 exact
int __fastcall LurDefPulled(Tuple *t)
{
    Tuple *dst = t->dst;
    int i = 0;
    int count = tlsContext.tls_ef74;
    for (; i < count; i++)
        if ((unsigned)((LurInvariantEntry *)tlsContext.pulled)[i].instr->dst->field_14 >> 2 == (unsigned)dst->field_14 >> 2)
            return 1;
    return 0;
}
