// build: ltcg
// Chooses the arcs of a function that get a counter: those outside a spanning tree of its flow graph. The counts of the
// arcs in the tree follow from them. Then places the probes.
#include "probe_info.h"
#include <string.h>
#include <excpt.h>
#include "context.h"

enum { KIND_RETURN = 0x0f, OP_CALL_INTRINSIC = 0x549 };
static const tagMEMPOOL PogoPool = (tagMEMPOOL)8;

static __forceinline CContext *Block()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block;
}

// The sort is here too: the link sees that it does not keep the addresses it gets. The real one is in sort_arcs.cpp.
enum { STACK_OVERFLOW = 0xc00000fd };
extern AccessControlled<tagARC **, ValidateNoWorkerWrite> g_103fa1e8;     // the arcs by index
extern AccessControlled<unsigned *, ValidateNoWorkerWrite> g_103fa1ec;    // the order of the indices

static __forceinline void Swap(unsigned *order, long a, long b)
{
    unsigned index = order[a];
    order[a] = order[b];
    order[b] = index;
}

__declspec(noinline) void __fastcall PogoQuickSortArcsRec(long low, long high)
{
    while (low >= 0 && low < high) {
        Swap(g_103fa1ec.value, low, (low + high) / 2);
        long last = low;
        for (long i = low + 1; i <= high; i++)
            if (g_103fa1e8.value[g_103fa1ec.value[i]]->count > g_103fa1e8.value[g_103fa1ec.value[low]]->count)
                Swap(g_103fa1ec.value, ++last, i);
        Swap(g_103fa1ec.value, low, last);
        PogoQuickSortArcsRec(low, last - 1);
        low = last + 1;
    }
}

__declspec(noinline) void __fastcall PogoQuickSortArcs(tagARC ***arcs, unsigned **order, long low, long high)
{
    g_103fa1e8.value = (tagARC **)getmem(PogoPool, ((unsigned &)Block()->arcCount) * 4);
    g_103fa1ec.value = (unsigned *)getmem(PogoPool, ((unsigned &)Block()->arcCount) * 4);
    memcpy(g_103fa1e8.value, *arcs, ((unsigned &)Block()->arcCount) * 4);
    memcpy(g_103fa1ec.value, *order, ((unsigned &)Block()->arcCount) * 4);
    __try {
        PogoQuickSortArcsRec(0, high);
    } __except (_exception_code() == STACK_OVERFLOW) {
        return;             // too deep: the arcs keep their order
    }
    *arcs = g_103fa1e8.value;
    *order = g_103fa1ec.value;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 0x80);
    return kind;
}

// The blocks joined by the tree so far form sets; each set is named by its last block, whose entry is -1.
// Whether arc joins two of them.
static __forceinline int Joins(int *joined, tagARC *arc)
{
    int from = arc->source->number;
    int to = arc->destination->number;
    while (joined[from] != -1)
        from = joined[from];
    while (joined[to] != -1)
        to = joined[to];
    return from != to;
}

static __forceinline void ListArcs(tagFUNC *func, tagARC **arcs)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
            arcs[arc->number] = arc;
}

// The arcs that are least likely to run get the largest weight, so that they join the tree first.
static __forceinline void StartOrder(tagARC **arcs, unsigned *order, POGOARCPROBE_ENUM *types)
{
    for (unsigned i = 0; i < ((unsigned &)Block()->arcCount); i++) {
        order[i] = i;
        if (types[i] == PAP_UNLIKELY)
            arcs[i]->count = 0x7fffffffffffffff;
    }
}

// @ 0x10202830 forced frame align pad; conv ?FgWeightGraph@@YIXPAUtagFUNC@@PAPAUtagARC@@H@Z dead=1; conv ?PogoBindCallProbe@@YIXPAUtagBLOCK@@PAVTuple@@@Z dead=0
void __fastcall PogoBindProbes(tagFUNC *func)
{
    FgFindDominatorsGraph(func->graph);
    LgBuildLoopGraphMinimal(func, (LG_OPTIONS)(Block()->optimizing && !FWvmSafe.value ? -1 : 0));
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgNumberArcs(func);
    tagARC **arcs = (tagARC **)getmem(PogoPool, ((unsigned &)Block()->arcCount) * 4);
    ListArcs(func, arcs);
    POGOARCPROBE_ENUM *types = (POGOARCPROBE_ENUM *)getmem(PogoPool, ((unsigned &)Block()->arcCount) * 4);
    PogoComputeArcProbeTypes(func, types);
    unsigned *order = (unsigned *)getmem(PogoPool, ((unsigned &)Block()->arcCount) * 4);
    FgWeightGraph(func, 0, 1);
    StartOrder(arcs, order, types);
    PogoQuickSortArcs(&arcs, &order, 0, ((unsigned &)Block()->arcCount) - 1);
    int *joined = (int *)getmem(PogoPool, Block()->blockCount * 4);
    memset(joined, 0xff, Block()->blockCount * 4);
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        if (KindOf(FgGetLastTuple(block)) == KIND_RETURN)
            joined[block->number] = func->graph->last->number;

    for (unsigned i = 0; i < ((unsigned &)Block()->arcCount); i++) {
        unsigned index = order[i];
        if (types[index] == PAP_NONE) {
            tagBLOCK *source = arcs[index]->source;
            int from = source->number;
            int to = arcs[index]->destination->number;
            while (joined[from] != -1)
                from = joined[from];
            while (joined[to] != -1)
                to = joined[to];
            if (from != to) {
                joined[from] = to;
            } else {
                for (tagARC *arc = source->preds; arc; arc = arc->nextIn)
                    if (Joins(joined, arc))
                        PogoHandleTrivialCycle(arc, types);
                for (tagARC *arc = arcs[index]->destination->preds; arc; arc = arc->nextIn)
                    if (Joins(joined, arc))
                        PogoHandleTrivialCycle(arc, types);
            }
        }
    }
    for (unsigned i = 0; i < ((unsigned &)Block()->arcCount); i++) {
        unsigned index = order[i];
        if (types[index] > PAP_TREE) {
            int from = arcs[index]->source->number;
            int to = arcs[index]->destination->number;
            while (joined[from] != -1)
                from = joined[from];
            while (joined[to] != -1)
                to = joined[to];
            if (from != to) {
                joined[from] = to;
                types[index] = PAP_NONE;
            }
        }
    }

    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->kind == KIND_BRANCH && IsRealBranch(t) && t->opcode != OP_BRANCH) {
                tagARC *taken, *notTaken;
                FgTakenNotTaken(block, &taken, &notTaken);
                if (types[taken->number] > PAP_COUNTED)
                    PogoProbeArc(func, block, t, ARC_TAKEN);
                if (types[notTaken->number] > PAP_COUNTED)
                    PogoProbeArc(func, block, t, ARC_FALLTHROUGH);
            } else if (t->kind == KIND_CALL || t->opcode == OP_CALL_INTRINSIC) {
                PogoBindCallProbe(block, t);
            }
        }
    }
    if (Block()->branchesSplit)
        PogoBindLateBranchProbes(func);
    freemem(PogoPool);
}
