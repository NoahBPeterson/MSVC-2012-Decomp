#include "ssa.h"
#include "context.h"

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
