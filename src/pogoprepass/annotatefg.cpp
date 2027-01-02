// build: ltcg
// Gives the counts of the profile to a flow graph that was read from the database: to its blocks, its arcs and its calls.
#include "probeinfo.h"
#include "arc.h"
#include "func.h"
#include <string.h>
#include "context.h"
#include "block.h"

struct tagGRAPHNODE;
struct tagGRAPHEDGE;

struct tagBLOCK;
// A call of a block.
struct ProbeLink {
    tagPROBEINFO *probe;                                // 0x00
    unsigned long callee;
    ProbeLink *next;                                    // 0x08
    unsigned char isEH : 1;                             // 0x0c
};
struct SwitchCase {
    int field_0;
    tagBLOCK *block;                                    // 0x04
    __int64 count;                                      // 0x08
    SwitchCase *next;                                   // 0x10
};
enum { ENDS_IN_BRANCH = 0, ENDS_IN_SWITCH = 2 };
struct BlockProbes {
    int field_0;
    ProbeLink *calls;                                   // 0x04
    tagPROBEINFO *probe;                                // 0x08, of the branch or switch at the end
    int field_c[3];
    int kind;                                           // 0x18
    tagBLOCK *defaultBlock;                             // 0x1c
    SwitchCase *cases;                                  // 0x20
    unsigned char startsWithEH : 1;                     // 0x24
};
struct tagPOGOCALLSITE {
    char field_0[0x1c];
    __int64 *values;                                    // 0x1c
    unsigned *callProbes;                               // 0x20
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; __forceinline void Set(T v) { value = v; } };
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoHasEH;
enum POGOCALLPROBETYPES { CALL_ENTERED, CALL_LEFT };

int PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);
void PogoFgPropagateCountsRegion(tagFLOWGRAPH *, tagBLOCK *, tagBLOCK *, int);
void PogoPrepAnnotateBranches(tagFLOWGRAPH *);

// The next four are marked in other files; the link needs to see here which registers they leave alone, and that they do
// not keep the addresses they are given.
__declspec(noinline) int PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = tlsContext.callsite->values[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}
__declspec(noinline) int PogoIsCallProbe(unsigned index)
{
    return (tlsContext.callsite->callProbes[index] >> 29) & 1;
}
__declspec(noinline) void PogoPrepSetFGCount(tagBLOCK *block, __int64 count)
{
    if (block->counted)
        return;
    block->count = count;
    block->counted = 1;
}

__declspec(noinline) int PogoGetCallInfoCount(tagPROBEINFO *probe, POGOCALLPROBETYPES type, __int64 *out)
{
    if (!PogoGetProfileCount(probe->id + probe->call.copy * 2 + type, out))
        return 0;
    if (probe->call.flags_4a & 0x10) {
        __int64 value = probe->call.count;
        if (value == -1)
            return 0;
        *out = value;
    }
    return 1;
}

static __forceinline tagARC *FindArc(tagBLOCK *from, tagBLOCK *to)
{
    return (tagARC *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
}

// @ 0x10217eb0 forced frame align on; conv _memset align; conv ?PogoFgPropagateCountsRegion@@YIXPAUtagFLOWGRAPH@@PAUtagBLOCK@@1H@Z dead=0; copyprop L43#11 off; copyprop L12#1 off; reg _link$1#1 edx; prio _probe$1 last; reg _left$1 edi; reg _left$2 ebx; prio _left$1 first; prio _left$2 2; swap 187; recalcload _targets$1 off; tailmerge L20,L40#1 off; order 3 2 < 1; order 5 1 < 2; order 26 2 < 1; order 27 2 < 1
void PogoPrepAnnotateFlowGraph(tagFLOWGRAPH *graph)
{
    memset(tlsContext.blockEntered, 0, tlsContext.blockCount * sizeof(int));
    memset(tlsContext.blockLeft, 0, tlsContext.blockCount * sizeof(__int64));
    FPogoHasEH.Set(0);
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        // What comes out of one call goes into the next.
        __int64 left = block->counted ? block->count : 0;
        __int64 leftCount = left;
        for (ProbeLink *link = ((BlockProbes *)block->field_24)->calls; link; link = link->next) {
            tagPROBEINFO *probe = link->probe;
            __int64 entered = left;
            __int64 enteredCount = entered;
            if (link->isEH) {
                FPogoHasEH.Set(1);
                PogoGetProfileCount(probe->id, &leftCount);
                if (!block->counted && link == ((BlockProbes *)block->field_24)->calls) {
                    ((BlockProbes *)block->field_24)->startsWithEH = 1;
                    entered = leftCount;
                }
            } else {
                tagPROBEINFO *targets = probe->call.targets;
                if (targets) {
                    entered = 0;
                    unsigned n = *targets->value.count;
                    if (n) {
                        __int64 *value = *targets->value.counts;
                        do {
                            entered += *value++;
                        } while (--n);
                    }
                } else {
                    if (!PogoIsCallProbe(probe->id))
                        continue;
                    if (!PogoGetCallInfoCount(probe, CALL_ENTERED, &enteredCount))
                        continue;
                    entered = enteredCount;
                }
                PogoGetCallInfoCount(probe, CALL_LEFT, &leftCount);
                if (entered < leftCount && targets)
                    entered = leftCount;
            }
            left = leftCount;
            tlsContext.blockLeft[block->number_u] = left;
            if (!block->counted) {
                tlsContext.blockEntered[block->number_u] = 1;
                PogoPrepSetFGCount(block, entered);
            }
            probe->branch.notTaken = entered - left;
        }
        BlockProbes *probes = (BlockProbes *)block->field_24;
        switch (probes->kind) {
        case ENDS_IN_BRANCH: {
            tagARC *first, *second;
            tagARC *notTaken, *taken;
            FgTakenNotTaken(block, &first, &second);
            tagPROBEINFO *branch = probes->probe;
            int known = PogoGetProfileCount(branch->id + branch->branch.copy * 2, &branch->branch.taken);
            taken = first;
            if (known && !taken->counted) {
                taken->counted = 1;
                taken->count = branch->branch.taken;
            }
            int index = branch->branch.copy * 2 + 1;
            index += branch->id;
            known = PogoGetProfileCount(index, &branch->branch.notTaken);
            notTaken = second;
            if (known && !notTaken->counted) {
                notTaken->counted = 1;
                notTaken->count = branch->branch.notTaken;
            }
            if (taken->counted && notTaken->counted && !block->counted)
                {
                __int64 a = taken->count, b = notTaken->count;
                PogoPrepSetFGCount(block, a + b);
            }
            break;
        }
        case ENDS_IN_SWITCH: {
            tagPROBEINFO *probe = probes->probe;
            if (probes->defaultBlock) {
                tagARC *arc = FindArc(block, probes->defaultBlock);
                arc->count = probe->value.defaultCount;
                arc->counted = 1;
            }
            if (!block->counted) {
                block->count = *probe->value.totals;
                block->counted = 1;
            }
            for (SwitchCase *c = ((BlockProbes *)block->field_24)->cases; c; c = c->next) {
                if (c->block) {
                    tagARC *arc = FindArc(block, c->block);
                    if (!arc->counted) {
                        arc->count = 0;
                        arc->counted = 1;
                    }
                    arc->count += c->count;
                }
            }
            for (tagARC *arc = block->succs; arc; arc = arc->nextOut) {
                if (!arc->counted) {
                    arc->count = 0;
                    arc->counted = 1;
                }
            }
            break;
        }
        }
    }
    PogoFgPropagateCountsRegion(graph, graph->first, graph->last, 0);
    PogoPrepAnnotateBranches(graph);
}
