// Checking whether a PAS index is conservatively aggregated.
#include "internal.h"
#include "context.h"

struct Aggregate {                                   // thread-local list of conservatively aggregated indexes
    Aggregate *next;                                 // +0
    unsigned pas;                                       // +4
    char pad[8];
    unsigned char flags;                                // +0x10
};

// @ 0x10050f70 forced 0,1,2,3,5/4
void __fastcall ItfCheckConservAggregatePasIndex(unsigned pas, int *outA, int *outB)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    Aggregate *e = state->aggregates;
    if (e) {
        do {
            if (e->pas == pas)
                break;
            e = e->next;
        } while (e);
        // A populated table contains an entry for the requested index.
        unsigned f = e->flags;
        *outA = f & 1;
        *outB = (f >> 1) & 1;
    } else {
        *outA = 1;
        *outB = 1;
    }
}
