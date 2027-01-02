// The profile records of a call graph node: clearing, copying, merging and updating them.
#include "datasets.h"
#include "context.h"

// A node without counts of its own is marked and gives those of its function.
static __forceinline tagPGDSIMPLECOUNTRECORD *CountsOf(tagCALLGRAPHNODE *node, tagPOGODATASET *data)
{
    tagPGDSIMPLECOUNTRECORD *counts = data->counts;
    if (!counts) {
        node->pogo->flags |= 0x10;
        counts = node->pogo->counts;
    }
    return counts;
}

// @ 0x10218290 exact
void PogoPrepClearPGDDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *data)
{
    tagPGDSIMPLECOUNTRECORD *counts = CountsOf(node, data);
    for (unsigned n = Read_pogo(node)->simpleProbes; n; --n)
        (counts++)->count = 0;
    for (unsigned n = Read_pogo(node)->valueProbes; n; --n)
        (counts++)->count &= 1;
}

// @ 0x102190e0 forced frame align pad
void PogoPrepMergePGDDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *into, tagPOGODATASET *from)
{
    tagPGDSIMPLECOUNTRECORD *intoCounts = CountsOf(node, into);
    tagPGDSIMPLECOUNTRECORD *fromCounts = from->counts;
    if (!fromCounts)
        fromCounts = node->pogo->counts;
    {
        // In a scope of its own: fromValues then takes the stack home of the parameter from.
        tagPGDVALUECOUNTRECORD *intoValues, *fromValues;
        PogoPrepMergeSimpleProbes(node->pogo->simpleProbes, intoCounts, fromCounts, &intoValues, &fromValues);
        PogoPrepMergeValueProbes(node->pogo->valueProbes, intoValues, fromValues, 1);
    }
}

static __forceinline bool HasValue(tagPROBEINFO *info, unsigned count, unsigned __int64 value)
{
    for (unsigned i = 0; i < count; ++i)
        if (value == info->records->values[i])
            return true;
    return false;
}

// @ 0x10218ea0 exact
int PogoPrepGetCombinedValueInfoSize(tagPROBEINFO *a, tagPROBEINFO *b)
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

// @ 0x10218920 forced 0,1,2,3,4,5,6,7~,9,10,11,12,13,8,14,15,16,17
void PogoPrepDecideLtcgLevelCodegen()
{
    if (!FPogoOptDeadFunc.value && FPogoNotOptEditedFunc.value)
        return;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (node->symbol->flags_ae & 0x800)
            continue;
        if (node->flags & 0x2000) {
            if (!FPogoOptDeadFunc.value || node->pogo->count)
                continue;
        } else {
            if (FPogoNotOptEditedFunc.value)
                continue;
            if (!FPogoOptDeadFunc.value && !node->pogo->count)
                continue;
        }
        if (!(node->flags & 0x100))
            node->flags |= 0x40000;
    }
}

// @ 0x102187d0 forced frame align pad+callee
tagPOGODATASET *PogoPrepCopyDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *from, unsigned pool)
{
    tagPOGODATASET *copy = PogoPrepAllocateDataSet(node, pool);
    copy->flags |= 2;
    memcpy(copy->blocks, from->blocks, node->pogo->blockCount * sizeof(__int64));
    memcpy(copy->arcs, from->arcs, node->pogo->arcCount * sizeof(__int64));
    copy->count = from->count;
    copy->dynamicInstructions = from->dynamicInstructions;
    copy->field_20 = from->field_20;
    if (from->values)
        copy->values = PogoPrepCopyValueInfo(from->values);
    copy->callers = from->callers;
    copy->counts = PogoPrepCreatePGDDataSet(node);
    PogoPrepMergePGDDataSet(node, copy, from);
    return copy;
}

// @ 0x1021a320 forced frame align pad
void PogoPrepUpdateDynInst(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee, tagPOGODATASET *data)
{
    if (!PogoPrepTotalDynInst.value)
        return;
    caller->pogo->dynamicInstructions += data->dynamicInstructions;
    callee->pogo->count -= data->count;
    callee->pogo->dynamicInstructions -= data->dynamicInstructions;
    if (data->count) {
        PogoPrepComputeStaticLiveInstDS(callee, data);
        caller->liveInstructions += data->liveInstructions - PogoInlineOverhead(0, callee);
        if (caller->liveInstructions < 0)
            caller->liveInstructions = 0;
    }
}

// @ 0x10218870 forced frame align pad+callee
tagPROBEINFO *PogoPrepCopyValueInfo(tagPROBEINFO *from)
{
    tagPROBEINFO *copy = PogoAnnotateValueOpFromPool(0, 0, 1, 0x14);
    if (from->info->count)
        AllocateValues(copy, from->info->count);
    CopyValues(copy, from);
    return copy;
}

// Where a value is counted: with its equal, or in a new slot.
static __forceinline unsigned SlotOf(tagPROBEINFO *into, unsigned count, tagPROBEINFO *from, unsigned i)
{
    unsigned slot;
    for (slot = 0; slot < count; ++slot)
        if (into->records->values[slot] == from->records->values[i])
            return slot;
    slot = into->info->count++;
    into->records->values[slot] = from->records->values[i];
    return slot;
}

// @ 0x10219190 exact
void PogoPrepMergeValueInfo(tagPROBEINFO *into, tagPROBEINFO *from)
{
    unsigned intoCount = into->info->count;
    if (!intoCount) {
        CopyValues(into, from);
        return;
    }
    for (unsigned i = 0; i < from->info->count; ++i) {
        unsigned slot = SlotOf(into, intoCount, from, i);
        into->hits->values[slot] += from->hits->values[i];
    }
}

// @ 0x10219530 exact
void PogoPrepOutputValueData(tagPGDVALUECOUNTRECORD *counts, tagPGDVALUEDATARECORD *data,
                             tagPGDFUNCRECORD *function, unsigned long offset)
{
    unsigned long at;
    if (function->flags & 1)
        at = function->newSimpleProbes;
    else
        at = function->simpleProbes;
    counts = (tagPGDVALUECOUNTRECORD *)((char *)counts + (offset + at * sizeof(tagPGDVALUECOUNTRECORD)));
    for (int i = 0; i < function->valueProbes; ++counts, ++i) {
        unsigned auxCount;
        tagPGDVALUEDATARECORD *values;
        if (!(counts->packed & 1)) {
            values = data + counts->offset;
            auxCount = counts->packed >> 1;
        } else {
            values = PogoPrepReadValueCountAux(counts, &auxCount);
        }
        unsigned n = auxCount;
        PogoDbStreamQueryCb(0xb, &at);
        PogoDbStreamAppend(0xb, values, n * sizeof(tagPGDVALUEDATARECORD));
        if (counts->packed & 1) {
            counts->packed &= ~1;
            free((void *)counts->packed);
            counts->packed = (counts->packed & 1) | n * 2;
        }
        counts->offset = at >> 4;
    }
}

// The two numbers of value probes of a function, where they stand: the original reads them from memory at each use.
static __forceinline unsigned short &ValueCountOf(PogoProbeCounts *counts)
{
    __assume(counts != 0);
    return counts->valueCount;
}

static __forceinline unsigned short &ValueProbesOf(PogoProbeCounts *counts)
{
    __assume(counts != 0);
    return counts->valueProbes;
}

// @ 0x1021a000 forced 0,1,2,3,4,5,7,8,9,11,12,13,14,10,15,6,16,17,18; frame align pad; counts entry=0 bi@41.0=0:0:0 bi@49.0=0:0:0 fill; speed off; reg _recorded$1 ecx; cse L2#5 off
int PogoPrepReadValueCounts(tagFLOWGRAPH *graph)
{
    ValueProbesOf(((PogoProbeCounts *&)tlsContext.callsite)) = ValueCountOf(((PogoProbeCounts *&)tlsContext.callsite));
    unsigned short recorded = tlsContext.tls_10814->valueCount;
    if (ValueProbesOf(((PogoProbeCounts *&)tlsContext.callsite)) != recorded) {
        if (PogoIncrementalAllowed.value)
            return 0;
        fatal(0x133, PogoPGDName.value);
    }
    if (ValueProbesOf(((PogoProbeCounts *&)tlsContext.callsite))) {
        tagPROBEINFO **probes = (tagPROBEINFO **)getmem(8, ValueProbesOf(((PogoProbeCounts *&)tlsContext.callsite)) * sizeof(tagPROBEINFO *));
        for (tagBLOCK *block = graph->blocks; block; block = block->next) {
            if (((tagBLOCKINFO *)block->field_24)->kind == 2)
                probes[((tagBLOCKINFO *)block->field_24)->probe->index] = ((tagBLOCKINFO *)block->field_24)->probe;
            for (tagARCLIST *arcs = ((tagBLOCKINFO *)block->field_24)->arcs; arcs; arcs = arcs->next) {
                tagARC *arc = arcs->arc;
                if (arc && arc->probeIndex)
                    probes[arc->probeIndex] = arc->probe;
            }
        }
        PogoValReadValueCountsEx(probes);
    }
    return 1;
}

// @ 0x10218fe0 exact
int PogoPrepMassageSwitchInfo(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *block = graph->blocks; block; block = block->next) {
        if (((tagBLOCKINFO *)block->field_24)->kind != 2)
            continue;
        tagPROBEINFO *probe = ((tagBLOCKINFO *)block->field_24)->probe;
        unsigned __int64 total = 0;
        for (tagSWITCHCASE *c = ((tagBLOCKINFO *)block->field_24)->cases; c; c = c->next)
            c->count = 0;
        tagSWITCHCASE *c = ((tagBLOCKINFO *)block->field_24)->cases;
        unsigned position = 1;
        for (unsigned i = 0; i < probe->info->count; ++i) {
            unsigned __int64 value = probe->records->values[i];
            if (value & 1) {
                total += probe->hits->values[i];
            } else {
                for (; value > position * 2; ++position) {
                    if (!c)
                        return 0;
                    c = c->next;
                }
                if (!c->label)
                    total += probe->hits->values[i];
                else
                    c->count = probe->hits->values[i];
            }
        }
        probe->total = total;
    }
    return 1;
}

static __forceinline void SetArc(tagPOGODATASET *data, int arc, __int64 count)
{
    if (arc >= 0 && (unsigned)arc < data->node->pogo->arcCount)
        data->arcs[arc] = count * 2;
}

// @ 0x10217d80 forced frame align pad
void PogoPrepAnnotateDataSet(tagSYMBOL *symbol, tagPOGODATASET *data, tagFLOWGRAPH *graph)
{
    tagCALLGRAPHNODE *node = symbol->node;
    data->count = graph->blocks->count;
    data->field_20 = node->pogo->field_5c;
    __int64 dynamic = 0;
    int live = 0;
    for (tagBLOCK *block = graph->blocks; block; block = block->next) {
        int instructions = ((tagBLOCKINFO *)block->field_24)->instructions;
        __int64 executed = block->count * instructions;
        dynamic += executed;
        if (dynamic)
            live += instructions;
        tagPROBEINFO *probe = ((tagBLOCKINFO *)block->field_24)->probe;
        if (probe) {
            if (((tagBLOCKINFO *)block->field_24)->kind == 0 && ((tagBLOCKINFO *)block->field_24)->call->flags & 0x800)
                SetArc(data, PogoInlineFoldableNum(node, ((tagBLOCKINFO *)block->field_24)->call->index, ((tagBLOCKINFO *)block->field_24)->call->argument), executed);
            else if (((tagBLOCKINFO *)block->field_24)->kind == 2 && probe->flags & 1)
                SetArc(data, PogoInlineFoldableNum(node, probe->index, -1), executed);
        }
    }
    data->liveInstructions = live;
    data->dynamicInstructions = dynamic;
    PogoPrepAddDataSetArcs(symbol, graph, data);
}

// @ 0x10219440 forced conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; frame align pad
void PogoPrepOptimization()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        tagSYMBOL *symbol = node->symbol;
        if (Read_node(symbol)->bottomUp.get_ipRefDerefParamsBv()) {
            SbvFree(Read_node(symbol)->bottomUp.get_ipRefDerefParamsBv());
            symbol->node->bottomUp.set_ipRefDerefParamsBv(0);
        }
        if (Read_node(symbol)->bottomUp.get_ipKillDerefParamsBv()) {
            SbvFree(Read_node(symbol)->bottomUp.get_ipKillDerefParamsBv());
            symbol->node->bottomUp.set_ipKillDerefParamsBv(0);
        }
        symbol->node->bottomUp.set_ipNoGlobalStateMods(false);
        symbol->node->bottomUp.set_ipNoGlobalStateRefs(false);
        if (node->pathsDone)
            continue;
        if ((symbol->flags_ae & 0x60) != 0x20 && node->pogo->data)
            node->pogo->data->path = node->path;
        if (node->flags & 0x1000 && node->combinedPath != -1)
            PogoPrepCombineDataSetsOnPath(node, node->path, node->combinedPath);
    }
}

// The two returns keep the loops' tests at their tops; a plain comparison would be repeated at the bottom.
static __forceinline int IsNode(unsigned i)
{
    if (i >= PogoPrepNodeCount.value)
        return 0;
    return 1;
}

// @ 0x10218bc0 forced frame align pad
void PogoPrepDynamicInfo()
{
    PogoPrepOptimization();
    PogoInlinePruneBadPICallSites();
    for (unsigned i = 0; IsNode(i); ++i) {
        tagCALLGRAPHNODE *node = g_103fa260.value[i];
        if (node->pogo->data)
            PogoPrepDynamicInfoDataSet(node, node->pogo->data);
        __int64 count = 0;
        for (tagPOGODATASET *data = node->pogo->dataSets; data; data = data->next) {
            PogoPrepDynamicInfoDataSet(node, data);
            if (node->flags & 0x100 && data->callers->field_0)
                count += data->count;
        }
        if (node->flags & 0x100 && (count == 0 || count < node->pogo->count * 9 / 10))
            PogoInlineUndoPartialInlinee(node->symbol);
    }
    PogoPrepTotalDynInst.value = 0;
    for (unsigned i = 0; IsNode(i); ++i)
        PogoPrepTotalDynInst += g_103fa260.value[i]->pogo->dynamicInstructions;
}
