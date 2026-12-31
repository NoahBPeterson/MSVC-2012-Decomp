// Post-dominator bit-vector setup, followed by the correction pass.
#include "block.h"
#include "context.h"
struct tagBV;
enum tagMEMPOOL { POOL_TWO = 2 };


struct tagFLOWGRAPH {
    char pad_0[4];
    tagBLOCK *last;         // 4
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;    // 8
};

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagBV *__fastcall FbvInit(tagBV *, tagMEMPOOL pool, unsigned long size);
void __fastcall FbvSetBit(tagBV *, unsigned long);
void __fastcall FbvSetAll(tagBV *, unsigned long);
void __fastcall FgCorrectPostDominators2(tagFUNC *);

// @ 0x1006f750 forced order 1 11 < 12; conv ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z align
void __fastcall FgFindPostDominators2(tagFUNC *func)
{
    tagBLOCK *block = func->graph->last;
    tagBV *bv = FbvCreate(POOL_TWO, ((unsigned long &)tlsContext.blockCount));
    block->dom_a0 = bv;
    FbvSetBit(bv, block->number_u);
    for (block = block->prev; block; block = block->prev) {
        bv = FbvInit(BvAllocPbv(POOL_TWO), POOL_TWO, ((unsigned long &)tlsContext.blockCount));
        block->dom_a0 = bv;
        FbvSetAll(bv, ((unsigned long &)tlsContext.blockCount));
    }
    FgCorrectPostDominators2(func);
}
