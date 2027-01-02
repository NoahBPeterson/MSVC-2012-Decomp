// build: ltcg
// Adds the counts of the loop copies that guard against zero trips to those of the loops, for branches and calls.
#include "probeinfo.h"
#include "context.h"
#include "block.h"
struct tagPOGOBRANCHINFO { int field_0[5]; int isZeroTrip; };
struct ProbeLink {
    tagPROBEINFO *probe;
    int field_4;
    ProbeLink *next;
};
struct BlockProbes {
    int field_0;
    ProbeLink *calls;
    tagPROBEINFO *branch;           // 0x08
    int field_c[3];
    int kind;                       // 0x18
};
struct tagFLOWGRAPH { tagBLOCK *first; };
enum POGOARCTYPES { ArcFirst, ArcSecond };
enum POGOCALLPROBETYPES { CallBefore, CallAfter };
struct tagPOGOCALLSITE {
    int field_0[8];
    unsigned *probeFlags;           // 0x20
};
tagPOGOBRANCHINFO *PogoLookupBranchInfo(tagPROBEINFO *);
int PogoGetProfileCount(unsigned, __int64 *);
void PogoSetBranchInfoCount(tagPROBEINFO *, POGOARCTYPES, __int64);
int PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
void PogoSetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64);
// The link knows that PogoIsCallProbe leaves ecx alone, so here is its body (0x10204b40).
__declspec(noinline) int PogoIsCallProbe(unsigned index)
{
    return (tlsContext.callsite->probeFlags[index] >> 29) & 1;
}
// @ 0x10218450 exact
int PogoPrepCombineZeroTripCounts(tagFLOWGRAPH *graph)
{
    __int64 extra;
    __int64 count;
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        BlockProbes *probes = (BlockProbes *)block->field_24;
        if (probes->kind != 0)
            continue;
        tagPROBEINFO *branch = probes->branch;
        if (!branch || branch->call.callSiteId != 0 || branch->branch.copy != 0)
            continue;
        tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(branch);
        if (!info || !info->isZeroTrip)
            continue;
        int base = branch->id;
        if (PogoGetProfileCount(base + 2, &extra)) {
            if (!PogoGetProfileCount(base, &count))
                return 0;
            PogoSetBranchInfoCount(branch, ArcFirst, count + extra);
        }
        base = branch->id;
        if (PogoGetProfileCount(base + 3, &extra)) {
            if (!PogoGetProfileCount(branch->branch.copy * 2 + 1 + base, &count))
                return 0;
            PogoSetBranchInfoCount(branch, ArcSecond, count + extra);
        }
        for (ProbeLink *link = ((BlockProbes *)block->field_24)->calls; link; link = link->next) {
            tagPROBEINFO *call = link->probe;
            if (!call)
                continue;
            int first = call->id;
            call->call.isCall = PogoIsCallProbe(first);
            if (!call->call.isCall)
                continue;
            if (!PogoGetProfileCount(first + call->call.copy * 2 + 2, &extra))
                return 0;
            if (!PogoGetCallInfoCount(call, CallBefore, &count))
                return 0;
            PogoSetCallInfoCount(call, CallBefore, count + extra);
            if (!PogoGetProfileCount(call->call.copy * 2 + 3 + call->id, &extra))
                return 0;
            if (!PogoGetCallInfoCount(call, CallAfter, &count))
                return 0;
            PogoSetCallInfoCount(call, CallAfter, count + extra);
        }
    }
    return 1;
}
