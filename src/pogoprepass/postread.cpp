// After reading a flow graph: announce it, massage switch info, and combine zero-trip counts.
// The two flags live in one thread block; spelling them as fields of one struct
// keeps the store to field_10744 ahead of the load of field_108b4, as in the original.
#include "context.h"

struct tagFLOWGRAPH;

int __fastcall PogoPrepMassageSwitchInfo(tagFLOWGRAPH *fg);
int __fastcall PogoPrepCombineZeroTripCounts(tagFLOWGRAPH *fg);

// @ 0x10219600 exact
int __fastcall PogoPrepPostRead(tagFLOWGRAPH *fg)
{
    tlsContext.countsOnly = 1;
    if (tlsContext.hasSwitches != 0) {
        if (PogoPrepMassageSwitchInfo(fg) == 0)
            return 0;
    }
    return PogoPrepCombineZeroTripCounts(fg) != 0;
}
