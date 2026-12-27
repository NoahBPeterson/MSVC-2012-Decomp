#include "ssa.h"
#include "context.h"

// Give `b` the same subset as `a`, and record `t` as that subset's tuple.
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t);

// @ 0x10197840 exact
unsigned __fastcall CleanSsaMakeSet(unsigned idx, Tuple *t)
{
    unsigned id = tlsContext.nextId;
    tlsContext.nextId = id + 1;
    ((int *&)tlsContext.setOf)[idx] = id;
    if (t) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
        copy->next = 0;
        tlsContext.members[id] = copy;
    }
    return id;
}
