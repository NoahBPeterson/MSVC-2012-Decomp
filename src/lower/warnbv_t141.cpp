// Lowering: clearing the warning bit vectors.
#include "context.h"
enum tagMEMPOOL : int { MEMPOOL_9 = 9 };
struct tagBV {
    void *words;
    unsigned char pool;
};

void __fastcall SbvFree(tagBV *bv);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

void __fastcall LoClearWarnBVs();

// @ 0x101b0210 exact
void __fastcall LoInitWarnBVs()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    tlsContext.divisionLines = bv;
    bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    tlsContext.remainderLines = bv;
}
