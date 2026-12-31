// End-of-pass cleanup of the per-thread SSA bookkeeping.
#include "tuple.h"
#include "context.h"
struct tagBV;
struct tagFUNC;


void __fastcall BvFreePbv(tagBV *);

// @ 0x1007cd30 exact
void __fastcall CleanSsaEnd(tagFUNC *)
{
    for (unsigned i = 0; i < ((unsigned &)tlsContext.nextId); ++i) {
        Tuple *t = tlsContext.members[i];
        if (t)
            Tuple::FreeList(t);
    }
    BvFreePbv(tlsContext.trackedRegs);
    tlsContext.trackedRegs = 0;
    tlsContext.nextId = 0;
    tlsContext.members = 0;
    tlsContext.tls_11cd0 = 0;
    tlsContext.setOf = 0;
}
