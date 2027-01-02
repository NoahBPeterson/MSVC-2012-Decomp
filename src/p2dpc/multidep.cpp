struct tagBV;
#include "symbol.h"
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);         // 0x100d3900
void SbvSetBit(tagBV *bv, unsigned long bit);                   // 0x10055950

class PointsToAnalysis {
    int TrackMultiDep(tagSYM *a, tagSYM *b);
};

// a depends on all of the aggregate b: record the dependency and mark b's base read and a's base written.
// @ 0x10237230 forced frame align pad
int PointsToAnalysis::TrackMultiDep(tagSYM *a, tagSYM *b)
{
    int changed = 0;
    if (!SbvTestBit(a->deps, b->key)) {
        SbvSetBit(a->deps, b->key);
        changed = 1;
    }
    if (!b->base->read) {
        b->base->read = 1;
        changed = 1;
    }
    if (!a->base->written) {
        a->base->written = 1;
        changed = 1;
    }
    return changed;
}
