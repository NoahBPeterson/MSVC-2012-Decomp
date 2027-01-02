#include "fleet/p2dpc_s016.h"

struct tagBV;
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);         // 0x100d3900
void SbvSetBit(tagBV *bv, unsigned long bit);                   // 0x10055950

class PointsToAnalysis {
public:
    char field_0[0x18];
    tagBV *state;                                      // 0x18
private:
    void TrackSym(tagSYM *s);
    static void PopulateSym(tagSYM *s);
};

// @ 0x10237290 forced frame align pad
void PointsToAnalysis::TrackSym(tagSYM *s)
{
    tagBV *bv = state;
    // A symbol already tracked is not populated again.
    if (!SbvTestBit(bv, (unsigned long)s->flags_20)) {
        SbvSetBit(bv, (unsigned long)s->flags_20);
        PopulateSym(s);
    }
}
