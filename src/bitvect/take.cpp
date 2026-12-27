// build: /O2
#include "storage.h"
#include "context.h"

static __forceinline CContext *getState()
{
    CContext *s = &tlsContext;
    __assume(s != 0);
    return s;
}

// @ 0x10126710 exact
tagBV *BvAllocPbv(tagMEMPOOL pool)
{
    tagBV *bv = getState()->freeVectors[pool];
    if (!bv)
        return (tagBV *)getmem(pool, sizeof(tagBV));
    getState()->freeVectors[pool] = bv->nextFree;
    bv->head = 0;
    return bv;
}
