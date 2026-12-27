// build: ltcg
// Adds the counts of the loop copies that guard against zero trips to those of the loops, for branches and calls.
#include "context.h"
struct tagPOGOBRANCHINFO { int field_0[5]; int isZeroTrip; };
struct tagPROBEINFO {
    int field_0[2];
    int base;                       // 0x08
    int field_c;
    int site;                       // 0x10
    unsigned char branch;
    char field_15[0x33];
    unsigned char call;             // 0x48
    unsigned char field_49 : 1;
    unsigned char isCall : 1;
};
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
struct tagBLOCK {
    tagBLOCK *next;
    int field_4[8];
    BlockProbes *probes;            // 0x24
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
        BlockProbes *probes = block->probes;
        if (probes->kind != 0)
            continue;
        tagPROBEINFO *branch = probes->branch;
        if (!branch || branch->site != 0 || branch->branch != 0)
            continue;
        tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(branch);
        if (!info || !info->isZeroTrip)
            continue;
        int base = branch->base;
        if (PogoGetProfileCount(base + 2, &extra)) {
            if (!PogoGetProfileCount(base, &count))
                return 0;
            PogoSetBranchInfoCount(branch, ArcFirst, count + extra);
        }
        base = branch->base;
        if (PogoGetProfileCount(base + 3, &extra)) {
            if (!PogoGetProfileCount(branch->branch * 2 + 1 + base, &count))
                return 0;
            PogoSetBranchInfoCount(branch, ArcSecond, count + extra);
        }
        for (ProbeLink *link = block->probes->calls; link; link = link->next) {
            tagPROBEINFO *call = link->probe;
            if (!call)
                continue;
            int first = call->base;
            call->isCall = PogoIsCallProbe(first);
            if (!call->isCall)
                continue;
            if (!PogoGetProfileCount(first + call->call * 2 + 2, &extra))
                return 0;
            if (!PogoGetCallInfoCount(call, CallBefore, &count))
                return 0;
            PogoSetCallInfoCount(call, CallBefore, count + extra);
            if (!PogoGetProfileCount(call->call * 2 + 3 + call->base, &extra))
                return 0;
            if (!PogoGetCallInfoCount(call, CallAfter, &count))
                return 0;
            PogoSetCallInfoCount(call, CallAfter, count + extra);
        }
    }
    return 1;
}
