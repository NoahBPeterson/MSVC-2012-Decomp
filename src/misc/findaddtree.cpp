#include "bitvector.h"

enum tagMEMPOOL { POOL_8 = 8 };
struct tagSSRTREE;
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SsrTreePopulateBvSyms(tagSSRTREE *tree, tagBV *symbols);
int SbvIsSubset(tagBV *of, tagBV *bv);
void SbvFree(tagBV *bv);
void SbvOr(tagBV *to, tagBV *from);

// 1 when the symbols of a tree are all in the set already, otherwise adds them.
// @ 0x101a9a30 forced 0,2,1
int SsrTreeFindAddTreeInTreeBv(tagBV *all, tagSSRTREE *tree)
{
    tagBV *symbols = BvAllocPbv(POOL_8);
    symbols->pool = POOL_8;
    SsrTreePopulateBvSyms(tree, symbols);
    int found = SbvIsSubset(all, symbols);
    if (!found)
        SbvOr(all, symbols);
    SbvFree(symbols);
    return found;
}
