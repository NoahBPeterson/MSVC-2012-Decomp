#include "bitvector.h"

enum tagMEMPOOL { POOL_0 };
tagBV *BvAllocPbv(tagMEMPOOL pool);
unsigned char SbvOrWithChange(tagBV *to, tagBV *from);
namespace InterProceduralExceptionOptimization {
class CppEHRegionNode {
    char field_0[0x28];
    tagBV *inFlight;
    int field_2c;
    char pool;
public:
    bool UpdateInFlightThrowInfoSymbols(tagBV *symbols);
};

// Adds the types that may be in flight in a region. True when that changed something.
// @ 0x10137ab0 exact
bool CppEHRegionNode::UpdateInFlightThrowInfoSymbols(tagBV *symbols)
{
    if (!inFlight) {
        tagMEMPOOL p = (tagMEMPOOL)pool;
        tagBV *bv = BvAllocPbv(p);
        bv->pool = (char)p;
        inFlight = bv;
    }
    return SbvOrWithChange(inFlight, symbols) ? true : false;
}
}
