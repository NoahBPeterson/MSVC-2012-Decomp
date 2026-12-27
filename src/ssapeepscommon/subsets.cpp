#include "ssa.h"
#include "context.h"

// An invented accessor: with a plain member read c2 keeps `id` out of the register that `b` arrives in.
static __forceinline int *Ids()
{
    int *&ids = ((int *&)tlsContext.setOf);
    __assume(&ids != 0);
    return ids;
}

// Give `b` the same subset as `a`, and record `t` as that subset's tuple.
// @ 0x1021f040 exact
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t)
{
    int id = Ids()[a];
    if (!id) {
        id = tlsContext.nextId++;
        Ids()[a] = id;
    }
    int other = tlsContext.nextId++;
    Ids()[b] = other;
    ((int *&)tlsContext.parentSet)[other] = id;
    if (t) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
        copy->next = tlsContext.members[other];
        tlsContext.members[other] = copy;
    }
}
