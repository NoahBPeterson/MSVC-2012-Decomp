// Recompute the data-flow equation. Once an earlier block has changed,
// the caller no longer needs a copy of the old set for comparison.
#include "storage.h"
#include "context.h"

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvFreeList(tagBV *);

// @ 0x1018ddb0 forced 0,1,3,2; frame align pad
void SbvCalcDataFlow(tagBV *out, tagBV *gen, tagBV *in, tagBV *kill, unsigned char *changed)
{
    if (!*changed) {
        int pool = out->pool;
        tagBV *old = BvAllocPbv((tagMEMPOOL)pool);
        old->pool = pool;
        SbvCopy(old, out);
        SbvCopy(out, in);
        SbvMinus(out, kill);
        SbvOr(out, gen);
        *changed = !SbvCmp(out, old);
        SbvFreeList(old);
        pool = old->pool;
        old->nextFree = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
        (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = old;
    } else {
        SbvCopy(out, in);
        SbvMinus(out, kill);
        SbvOr(out, gen);
    }
}
