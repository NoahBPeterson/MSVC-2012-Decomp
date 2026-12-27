// Allocates a temporary bit vector and searches for an initial partial-inline candidate.
#include "context.h"
struct tagFUNC;
struct tagBV;
enum tagMEMPOOL { POOL_8 = 8 };

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long size);
int __fastcall PtInlFindInitialPartialInlineeAux(tagFUNC *fn, tagBV *bv, int *out);
void __fastcall BvFreePbv(tagBV *bv);

// @ 0x1017fad0 exact
int __fastcall PtInlFindInitialPartialInlinee(tagFUNC *fn, int *out)
{
    tagBV *bv = FbvCreate(POOL_8, ((unsigned long &)tlsContext.blockCount));
    int res = PtInlFindInitialPartialInlineeAux(fn, bv, out);
    BvFreePbv(bv);
    return res;
}
