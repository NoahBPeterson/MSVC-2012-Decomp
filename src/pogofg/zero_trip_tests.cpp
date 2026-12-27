// build: ltcg
// Branches and calls that c2 copied after the program was instrumented: a loop's test in front of the loop has counters of
// its own, which are added to those of the test they were copied from.
#include "flow_counts.h"
#include "context.h"

struct tagPOGOCALLSITE;
struct tagPOGOBRANCHINFO {
    tagPOGOBRANCHINFO *next;
    unsigned short id;                                  // 0x4
    unsigned short field_6;
    int type;                                           // 0x8
    int status;                                         // 0xc: a POGOBRANCHSTATUS
    unsigned char copy;                                 // 0x10
    char field_11[3];
    int merged;                                         // 0x14
};
enum POGOBRANCHSTATUS { BRANCH_NORMAL = 0, BRANCH_REVERSED = 1 };
enum POGOBRANCHTYPE { BRANCH_TYPE_0 = 0 };
enum POGOARCTYPES { ARC_TAKEN = 0, ARC_NOT_TAKEN = 1 };
enum POGOCALLPROBETYPES { CALL_ENTERED = 0, CALL_LEFT = 1 };
tagPOGOBRANCHINFO *PogoLookupBranchInfo(tagPROBEINFO *);
tagPOGOBRANCHINFO *PogoLookupBranchInfoFromData(tagPOGOCALLSITE *, unsigned, unsigned, POGOBRANCHTYPE);
POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *);
int PogoBranchStatusIsLive(POGOBRANCHSTATUS);
void PogoSetBranchInfoCount(tagPROBEINFO *, POGOARCTYPES, __int64);
void PogoSetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64);
int PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
int PogoGetProfileCount(unsigned, __int64 *);

// Marked in another file; the linker needs to see here which registers it leaves alone.
__declspec(noinline) int PogoIsCallProbe(unsigned index)
{
    return (((ProbeCounters *)tlsContext.callsite)->callProbes[index] >> 29) & 1;
}

// The assertion after the read keeps the number in a register.
static __forceinline int IdOf(tagPROBEINFO *probe)
{
    int id = probe->id;
    __assume(probe != 0);
    return id;
}

// Returns whether the counts were all there.
// @ 0x1020a780 forced reg _id$1 edx; order 10 2 < 1
int PogoFgCheckZeroTripTestsAndCalls(tagFUNC *func, int)
{
    __int64 copied;
    __int64 count;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *branch = block->last->prev;
        if (branch->kind != KIND_BRANCH || !MayFallThrough(branch) || branch->opcode == OP_JUMP_IF)
            continue;
        tagPROBEINFO *probe = branch->probe;
        if (!probe)
            return 0;
        if (probe->merged)
            continue;
        ((ProbeCounters *&)tlsContext.callsite) = probe->counters;
        tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(probe);
        if (!info)
            return 0;
        unsigned char copy = probe->copy;
        if (copy == 1) {
            info->merged = 1;
            continue;
        }
        int reversed;
        tagPOGOBRANCHINFO *original =
            PogoLookupBranchInfoFromData((tagPOGOCALLSITE *)probe->counters, probe->id, 1, (POGOBRANCHTYPE)probe->merged);
        if (original) {
            if (original->merged || !PogoBranchStatusIsLive(PogoGetBranchStatus(probe)))
                continue;
            reversed = original->status == BRANCH_REVERSED;
            reversed ^= PogoGetBranchStatus(probe) == BRANCH_REVERSED;
        } else {
            if (!info->merged)
                continue;
            reversed = 0;
        }
        if (PogoGetProfileCount(IdOf(probe) + 2, &copied)) {
            int counter = IdOf(probe) + copy * 2;
            int arc = reversed != 0;
            if (!PogoGetProfileCount(counter + arc, &count))
                return 0;
            PogoSetBranchInfoCount(probe, (POGOARCTYPES)arc, count + copied);
        }
        if (PogoGetProfileCount(IdOf(probe) + 3, &copied)) {
            int counter = IdOf(probe) + probe->copy * 2;
            int arc = reversed == 0;
            if (!PogoGetProfileCount(counter + arc, &count))
                return 0;
            PogoSetBranchInfoCount(probe, (POGOARCTYPES)arc, count + copied);
        }
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->kind != KIND_CALL)
                continue;
            tagPROBEINFO *call = t->probe;
            if (!call)
                continue;
            ((ProbeCounters *&)tlsContext.callsite) = call->counters;
            call->isCall = PogoIsCallProbe(call->id);
            if (!call->isCall)
                continue;
            unsigned index = call->id + call->field_48 * 2 + 2;
            if (!PogoIsCallProbe(index))
                continue;
            if (!PogoGetProfileCount(index, &copied) || !PogoGetCallInfoCount(call, CALL_ENTERED, &count))
                return 0;
            PogoSetCallInfoCount(call, CALL_ENTERED, count + copied);
            if (!PogoGetProfileCount(call->id + call->field_48 * 2 + 3, &copied) ||
                !PogoGetCallInfoCount(call, CALL_LEFT, &count))
                return 0;
            PogoSetCallInfoCount(call, CALL_LEFT, count + copied);
        }
    }
    return 1;
}
