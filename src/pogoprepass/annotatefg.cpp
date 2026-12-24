// build: ltcg
// Gives the counts of the profile to a flow graph that was read from the database: to its blocks, its arcs and its calls.
#include <string.h>

struct tagFLOWGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;

struct ValueCount {
    unsigned count;                                     // 0x00
};
struct ValueRecords {
    __int64 *values;                                    // 0x00
};
// What an indirect call was made to.
struct TargetProbe {
    int field_0[4];
    ValueCount *valueCount;                             // 0x10
    ValueRecords *targets;                              // 0x14, each plus 1
    ValueRecords *hits;                                 // 0x18, how often each was called
};
struct tagPROBEINFO {
    int field_0[2];
    int first;                                          // 0x08, the number of the probe's first counter
    int field_c;
    int field_10;
    unsigned char copy;                                 // 0x14, which copy of the branch it is
    char field_15[3];
    TargetProbe *targets;                               // 0x18, of an indirect call
    __int64 *total;                                     // 0x1c, how often a switch ran
    __int64 taken;                                      // 0x20
    __int64 notTaken;                                   // 0x28; of a call: the calls that did not come back
    __int64 defaultCount;                               // 0x30, of a switch
    int field_38[2];
    __int64 fixedCount;                                 // 0x40, -1: none
    unsigned short site;                                // 0x48
    unsigned short flags;                               // 0x4a
};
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
struct tagARC {
    tagARC *nextSucc;                                   // 0x00
    tagARC *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;                                       // 0x0c
    int flags;
    int field_14;
    __int64 count;                                      // 0x18
    unsigned char counted;                              // 0x20
};
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;                                      // 0x0c
    int field_10[5];
    BlockProbes *probes;                                // 0x24
    char field_28[0xb8 - 0x28];
    unsigned number;                                    // 0xb8
    unsigned char counted;                              // 0xbc
    char field_bd[0xd0 - 0xbd];
    __int64 count;                                      // 0xd0
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                                    // 0x00
    tagBLOCK *last;                                     // 0x04
};
struct ProbeCounters {
    char field_0[0x1c];
    __int64 *values;                                    // 0x1c
    unsigned *callProbes;                               // 0x20
};
struct ThreadState {
    char field_0[0xdc50];
    unsigned blockCount;                                // 0xdc50
    char field_dc54[0x107c0 - 0xdc54];
    ProbeCounters *current;                             // 0x107c0
    char field_107c4[0x10868 - 0x107c4];
    int *blockEntered;                                  // 0x10868, by block number: the block's calls say how often it ran
    int field_1086c[2];
    __int64 *blockLeft;                                 // 0x10874, by block number: how often its last call came back
};
__declspec(thread) ThreadState tls_0;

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
    __int64 count = tls_0.current->values[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}
__declspec(noinline) int PogoIsCallProbe(unsigned index)
{
    return (tls_0.current->callProbes[index] >> 29) & 1;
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
    if (!PogoGetProfileCount(probe->first + probe->site * 2 + type, out))
        return 0;
    if (probe->flags & 0x10) {
        __int64 value = probe->fixedCount;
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
    memset(tls_0.blockEntered, 0, tls_0.blockCount * sizeof(int));
    memset(tls_0.blockLeft, 0, tls_0.blockCount * sizeof(__int64));
    FPogoHasEH.Set(0);
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        // What comes out of one call goes into the next.
        __int64 left = block->counted ? block->count : 0;
        __int64 leftCount = left;
        for (ProbeLink *link = block->probes->calls; link; link = link->next) {
            tagPROBEINFO *probe = link->probe;
            __int64 entered = left;
            __int64 enteredCount = entered;
            if (link->isEH) {
                FPogoHasEH.Set(1);
                PogoGetProfileCount(probe->first, &leftCount);
                if (!block->counted && link == block->probes->calls) {
                    block->probes->startsWithEH = 1;
                    entered = leftCount;
                }
            } else {
                TargetProbe *targets = probe->targets;
                if (targets) {
                    entered = 0;
                    unsigned n = targets->valueCount->count;
                    if (n) {
                        __int64 *value = targets->hits->values;
                        do {
                            entered += *value++;
                        } while (--n);
                    }
                } else {
                    if (!PogoIsCallProbe(probe->first))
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
            tls_0.blockLeft[block->number] = left;
            if (!block->counted) {
                tls_0.blockEntered[block->number] = 1;
                PogoPrepSetFGCount(block, entered);
            }
            probe->notTaken = entered - left;
        }
        BlockProbes *probes = block->probes;
        switch (probes->kind) {
        case ENDS_IN_BRANCH: {
            tagARC *first, *second;
            tagARC *notTaken, *taken;
            FgTakenNotTaken(block, &first, &second);
            tagPROBEINFO *branch = probes->probe;
            int known = PogoGetProfileCount(branch->first + branch->copy * 2, &branch->taken);
            taken = first;
            if (known && !taken->counted) {
                taken->counted = 1;
                taken->count = branch->taken;
            }
            int index = branch->copy * 2 + 1;
            index += branch->first;
            known = PogoGetProfileCount(index, &branch->notTaken);
            notTaken = second;
            if (known && !notTaken->counted) {
                notTaken->counted = 1;
                notTaken->count = branch->notTaken;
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
                arc->count = probe->defaultCount;
                arc->counted = 1;
            }
            if (!block->counted) {
                block->count = *probe->total;
                block->counted = 1;
            }
            for (SwitchCase *c = block->probes->cases; c; c = c->next) {
                if (c->block) {
                    tagARC *arc = FindArc(block, c->block);
                    if (!arc->counted) {
                        arc->count = 0;
                        arc->counted = 1;
                    }
                    arc->count += c->count;
                }
            }
            for (tagARC *arc = block->succs; arc; arc = arc->nextSucc) {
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
