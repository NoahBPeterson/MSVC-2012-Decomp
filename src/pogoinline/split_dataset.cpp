// build: ltcg /Ob1
// Divides the counts of a partly inlined function between the part that is inlined and the remainder.
#include "partial_inline.h"
#include "context.h"

tagPOGODATASET *PogoPrepAllocateDataSet(tagCALLGRAPHNODE *, unsigned long);
tagPGDSIMPLECOUNTRECORD *PogoPrepCreatePGDDataSet(tagCALLGRAPHNODE *);
tagPROBEINFO *PogoAnnotateValueOpFromPool(Tuple *, __int64, unsigned, int);
void PogoPrepMergeValueProbes(unsigned short, tagPGDVALUECOUNTRECORD *, tagPGDVALUECOUNTRECORD *, int);
void PogoInlineSplitCountsBlock(tagBLOCK *, tagPOGODATASET *, tagPOGODATASET *, __int64);
void GrInitUnvisited(tagGRAPH *);
void GrInitUnvisited2(tagGRAPH *);
int PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *, tagBLOCK *, __int64, int, tagBV *, int *);
tagBLOCKLIST *PogoInlineFindRmdrEntries(tagFLOWGRAPH *, tagPOGODATASET *, tagBV *, tagBV *);
tagBLOCKLIST *PogoInlinePruneRmdr(tagFLOWGRAPH *, tagBV *, tagBV *, tagBLOCKLIST *);
int PogoInlineThwartedPath(tagFUNC *, tagBLOCK *, tagBV *, tagBV *);
void PogoInlineMarkDirectSubstParams(tagFUNC *, tagPOGODATASET *, tagBV *);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)

// @ 0x10211a30 forced frame align on; order 2 11 < 9
void PogoInlineSplitDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *data, tagBV *entries, tagBLOCKLIST *)
{
    tagFLOWGRAPH *graph = node->profile->graph;
    tagPOGODATASET *rest = PogoPrepAllocateDataSet(node, -1);
    rest->flags |= 4;
    rest->size = 0;
    rest->id = data->id;
    rest->record = PogoPrepCreatePGDDataSet(node);
    rest->sites = FbvCreate((tagMEMPOOL)POOL_POGO, node->profile->callees + 1);
    if (data->targets) {
        tagPROBEINFO *targets = PogoAnnotateValueOpFromPool(0, 0, 1, POOL_POGO);
        unsigned bytes = *data->targets->values.size * sizeof(__int64);
        *targets->values.keys = (__int64 *)getmem(POOL_POGO, bytes);
        memcpy(*targets->values.keys, *data->targets->values.keys, bytes);
        *targets->values.counts = (__int64 *)getmem(POOL_POGO, bytes);
        rest->targets = targets;
    }
    data->remainder = rest;
    tagPGDVALUECOUNTRECORD *from = data->record->counts + node->profile->valueCounts;
    PogoPrepMergeValueProbes(node->profile->values, rest->record->counts + node->profile->valueCounts, from, 0);
    CContext *state = &tlsContext;
    __assume(state != 0);
    tagBV *reach = FbvCreate((tagMEMPOOL)8, ((unsigned long &)state->blockCount));
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        if (block->flags & BLOCK_INLINED) {
            FbvCopy(reach, block->dominators_a8);
            FbvAnd(reach, entries);
            if (FbvIsEmpty(reach))
                continue;
            block->flags |= BLOCK_REMAINDER;
            PogoInlineSplitCountsBlock(block, data, rest, 0);
        } else {
            block->flags |= BLOCK_REMAINDER;
            PogoInlineSplitCountsBlock(block, data, rest, block->count);
            if (FbvTestBit(entries, block->number_u))
                for (tagARC *arc = block->preds; arc; arc = arc->nextIn)
                    if (arc->source->flags & BLOCK_INLINED)
                        rest->calls += arc->count;
        }
    }
    BvFreePbv(reach);
}

// Splits a function into a hot part, which is inlined, and a remainder. 0 when that is not worth it or not possible.
// @ 0x10210700 forced frame align on; reg _size$1 eax
int PogoInlineFindPartialInlinee(tagFUNC *func, tagPOGODATASET *data)
{
    tagSYMBOL *symbol = func->sym;
    tagCALLGRAPHNODE *node = symbol->node;
    tagFLOWGRAPH *graph = node->profile->graph;
    tagBV *edges = NewSet(POOL_POGO);
    data->partial = edges;
    if ((symbol->field_ae & INLINE_ASKED) == INLINE_ALWAYS || !graph->first->count)
        return 0;
    GrInitUnvisited((tagGRAPH *)graph);
    GrInitUnvisited2((tagGRAPH *)graph);
    {
        int ends = 0;
        if (!PogoInlineMarkPtInlBlocks(graph, graph->first, 0, node->callSize, edges, &ends) || !edges->words || !ends)
            return 0;
    }
    ((unsigned long &)tlsContext.blockCount) = graph->last->number_u;
    ((unsigned long &)tlsContext.blockCount)++;
    unsigned long size = ((unsigned long &)tlsContext.blockCount);
    tagBV *entries = FbvCreate((tagMEMPOOL)POOL_LOCAL, size);
    tagBLOCKLIST *list = PogoInlineFindRmdrEntries(graph, data, edges, entries);
    if (!list)
        return 0;
    list = PogoInlinePruneRmdr(graph, edges, entries, list);
    if (!list)
        return 0;
    GrInitUnvisited((tagGRAPH *)func->blocks);
    tagBV *reached = FbvCreate((tagMEMPOOL)POOL_LOCAL, func->blocks->last->number_u + 1);
    if (PogoInlineThwartedPath(func, func->blocks->first, edges, reached))
        return 0;
    PogoInlineSplitDataSet(node, data, entries, list);
    PogoInlineMarkDirectSubstParams(func, data, reached);
    ((unsigned long &)tlsContext.blockCount) = graph->last->number_u;
    ++((unsigned long &)tlsContext.blockCount);
    BvFreePbv(reached);
    return 1;
}
