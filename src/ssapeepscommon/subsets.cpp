#include "ssa.h"

struct CleanSsaState {
    int nextId;                     // 0x123e0
    Tuple **tuples;                 // 0x123e4
    int *ids;                       // 0x123e8
    int *previous;                  // 0x123ec
};

extern __declspec(thread) CleanSsaState tls_123e0;

// An invented accessor: with a plain member read c2 keeps `id` out of the register that `b` arrives in.
static __forceinline int *Ids()
{
    int *&ids = tls_123e0.ids;
    __assume(&ids != 0);
    return ids;
}

// Give `b` the same subset as `a`, and record `t` as that subset's tuple.
// @ 0x1021f040 exact
void CleanSsaMakeSubset(unsigned a, unsigned b, Tuple *t)
{
    int id = Ids()[a];
    if (!id) {
        id = tls_123e0.nextId++;
        Ids()[a] = id;
    }
    int other = tls_123e0.nextId++;
    Ids()[b] = other;
    tls_123e0.previous[other] = id;
    if (t) {
        Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
        copy->next = tls_123e0.tuples[other];
        tls_123e0.tuples[other] = copy;
    }
}
