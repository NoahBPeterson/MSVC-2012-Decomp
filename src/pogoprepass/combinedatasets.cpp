// build: ltcg
// Adding one profile record of a call graph node to another, and combining the records of two inline paths.
// Both functions rely on registers their callees leave alone, so the callees' bodies stand in this file too.
#include "datasets.h"

// The body in dataset.cpp: it leaves node and path in their registers for the caller.
__declspec(noinline) tagPOGODATASET *PogoPrepLocateDataSet(tagCALLGRAPHNODE *node, unsigned long path)
{
    for (tagPOGODATASET *data = node->pogo->dataSets; data; data = data->next)
        if (data->path == path)
            return data;
    return 0;
}

// The body in datasets.cpp: it leaves both arguments in their registers.
static __forceinline bool HasValue(tagPROBEINFO *info, unsigned count, unsigned __int64 value)
{
    for (unsigned i = 0; i < count; ++i)
        if (value == info->records->values[i])
            return true;
    return false;
}

__declspec(noinline) int PogoPrepGetCombinedValueInfoSize(tagPROBEINFO *a, tagPROBEINFO *b)
{
    if (!a)
        return b->info->count;
    if (!b)
        return a->info->count;
    unsigned total = b->info->count;
    unsigned countA = a->info->count;
    for (unsigned i = 0; i < countA; ++i) {
        if (!HasValue(b, b->info->count, a->records->values[i]))
            ++total;
    }
    return total;
}
// @ 0x10217580 forced frame align pad+callee
void PogoPrepAddDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *into, tagPOGODATASET *from)
{
    unsigned n = node->pogo->blockCount;
    for (unsigned i = 0; i < n; ++i)
        into->blocks[i] += from->blocks[i];
    n = node->pogo->arcCount;
    for (unsigned i = 0; i < n; ++i)
        into->arcs[i] += from->arcs[i];
    into->count += from->count;
    into->dynamicInstructions += from->dynamicInstructions;
    if (from->field_20 > into->field_20)
        into->field_20 = from->field_20;
    tagPROBEINFO *fromValues = from->values;
    tagPROBEINFO *intoValues = into->values;
    if (fromValues) {
        if (!intoValues) {
            into->values = PogoPrepCopyValueInfo(fromValues);
        } else {
            unsigned size = PogoPrepGetCombinedValueInfoSize(fromValues, intoValues);
            if (size > intoValues->info->count) {
                tagPROBEINFO *merged = PogoAnnotateValueOpFromPool(0, 0, 1, 0x14);
                AllocateValues(merged, size);
                CopyValues(merged, fromValues);
                PogoPrepMergeValueInfo(merged, intoValues);
                into->values = merged;
            } else {
                PogoPrepMergeValueInfo(intoValues, fromValues);
            }
        }
    }
    PogoPrepMergePGDDataSet(node, into, from);
    if (node->flags & 0x100) {
        tagBV *callers = BvAllocPbv((tagMEMPOOL)0x14);
        callers->pool = 0x14;
        into->callers = callers;
    }
}

// @ 0x10218300 forced frame align pad
void PogoPrepCombineDataSetsOnPath(tagCALLGRAPHNODE *node, unsigned intoPath, unsigned fromPath)
{
    if (node->pathsDone)
        return;
    tagPOGODATASET *from = PogoPrepLocateDataSet(node, fromPath);
    if (!from)
        return;
    if (from->field_44) {
        PogoInlineUndoPartialInlineDS(node, from);
        SbvFreeList(from->callers);
    }
    tagPOGODATASET *into = PogoPrepLocateDataSet(node, intoPath);
    if (!into && intoPath != node->path) {
        if (from->flags & 2) {
            into = from;
            from = 0;
            into->path = intoPath;
        } else {
            into = PogoPrepCopyDataSet(node, from, intoPath);
        }
    } else {
        if (intoPath == node->path) {
            into = node->pogo->data;
            if (!into) {
                into = PogoPrepAllocateDataSet(node, -1);
                node->pogo->data = into;
                into->path = node->path;
            }
        }
        PogoPrepAddDataSet(node, into, from);
    }
    into->liveInstructions = -1;
    if (from) {
        tagPOGODATASET *link = node->pogo->dataSets;
        if (link == from) {
            node->pogo->dataSets = from->next;
            if (node->pogo->lastDataSet == from)
                node->pogo->lastDataSet = 0;
        } else {
            for (; link; link = link->next)
                if (link->next == from)
                    break;
            link->next = from->next;
            if (node->pogo->lastDataSet == from)
                node->pogo->lastDataSet = link;
        }
        from->next = PogoDataSetsFreeList.value;
        PogoDataSetsFreeList.value = from;
    }
    for (tagCALLEE *callee = node->callees; callee; callee = callee->next)
        for (tagCALLSITE *site = callee->sites; site; site = site->next)
            if (site->pathOffset != -1)
                PogoPrepCombineDataSetsOnPath(callee->node, intoPath + site->pathOffset,
                                              fromPath + site->pathOffset);
}
