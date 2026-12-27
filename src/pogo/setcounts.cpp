#include "fleet/pogo_s021.h"
#include "context.h"

// Record the count for one branch arc of a probe.
// @ 0x102072f0 exact
void __fastcall PogoSetBranchInfoCount(tagPROBEINFO *pi, POGOARCTYPES arc, __int64 count)
{
    unsigned index = pi->field_8 + pi->field_14 * 2 + arc;
    ((PogoCounts *)tlsContext.callsite)->table->counts[index] = count;
}

// Record the count for one call-probe type of a probe.
// @ 0x102073c0 exact
void __fastcall PogoSetCallInfoCount(tagPROBEINFO *pi, POGOCALLPROBETYPES type, __int64 count)
{
    unsigned index = pi->field_8 + pi->field_48 * 2 + type;
    ((PogoCounts *)tlsContext.callsite)->table->counts[index] = count;
}
