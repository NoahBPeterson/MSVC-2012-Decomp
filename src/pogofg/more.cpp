// More profile-guided flow-graph passes (pogofg.obj).
#include "fleet/pogofg_s048.h"

// @ 0x1020e950 exact
// other: small tuple-kind loop; source outline only.
void __fastcall PogoFgSetSegmentLoc(tagFUNC *func)
{
    int seg = 0;
    PogoTuple *t = ((tagBLOCK *)func->graph->first)->first;
    for (; t; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x11 || kind == 0x1a)
            *(unsigned char *)&t->field_24 = (unsigned char)seg;
        else if (kind == 0x16 && t->opcode == 0x59f)
            ++seg;
    }
}

void __fastcall PogoFgPrepForAnnotation(tagFUNC *func, int flag);

// @ 0x1020b440 open
// other: fixes merges of tuple chains.
void __fastcall PogoFgFixMerge(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
}

// @ 0x1020d1c0 open
// other: aborts on count inconsistency.
void __fastcall PogoFgInconsistencyAbort(tagFUNC *func)
{
    (void)func;
}

// @ 0x1020af90 open
// other: dynamic instruction count.
__int64 __fastcall PogoFgDynamicInstrCount(tagFUNC *func)
{
    (void)func;
    return 0;
}

// @ 0x1020d2c0 open
// other: flow graph initialization.
void __fastcall PogoFgInitFlowGraph(tagFUNC *func, int flag)
{
    (void)func; (void)flag;
}

// @ 0x1020b300 open
// other: fixes conditional branch pairs.
void __fastcall PogoFgFixJccToJcc(Tuple *a, Tuple *b, int flag)
{
    (void)a; (void)b; (void)flag;
}

// @ 0x1020e4b0 open
// other: scale counts propagation.
void __fastcall PogoFgScaleCountsPropagation(tagFUNC *func)
{
    (void)func;
    tls_10760 = 1;
}

// @ 0x1020d5a0 open
// other: final flow graph preparation.
void __fastcall PogoFgPrepFinalFG(tagFUNC *func)
{
    (void)func;
}

// @ 0x1020a070 open
// other: airlock count computation.
__int64 __fastcall PogoFgAirlockCount(tagARC *arc, tagBLOCK *block)
{
    (void)arc; (void)block;
    return 0;
}

// @ 0x1020cef0 open
// other: scale region lookup.
tagBLOCK *__fastcall PogoFgGetScaleRegion(tagFUNC *func, tagBLOCK *block, Tuple *tuple, int flag)
{
    (void)func; (void)block; (void)tuple; (void)flag;
    return 0;
}

// @ 0x1020e120 open
// other: removes simulated SEH flow.
int __fastcall PogoFgRemoveSimulatedSEHFlow(tagFUNC *func)
{
    (void)func;
    return 0;
}

// @ 0x1020dd20 open
// other: push counts up through tuples.
void __fastcall PogoFgPushCountsUp(Tuple *tuple, __int64 count)
{
    (void)tuple; (void)count;
}

// @ 0x1020e320 open
// other: scale counts by probability.
void __fastcall PogoFgScaleCountsProbability(tagFUNC *func)
{
    (void)func;
}

// @ 0x1020a250 open
// other: annotation propagation driver.
int __fastcall PogoFgAnnotationPropagation(tagFUNC *func)
{
    tls_1087c = 0;
    FgNumberBlocksHelper(func->graph, 0, 1);
    PogoFgInitFlowGraph(func, 1);
    if (PogoFgExpandFlow(func)) {
        FgNumberBlocksHelper(func->graph, 0, 1);
        PogoFgPrepForAnnotation(func, 1);
        PogoFgRemoveRedundantExceptProbes(func);
        PogoFgGatherCounts(func);
        PogoFgInitIgnoredArcs(func);
        PogoAnnotateBranches(func);
    }
    return 1;
}

// A pair of blocks in the scale-region list.
struct RegionPair {
    RegionPair *next;
    tagBLOCK *a;
    tagBLOCK *b;
    void *field_c;
};

// @ 0x1020d030 open
// other: tail-recursion elimination handling.
void __fastcall PogoFgHandleTRE(tagBLOCK *block, Tuple *a, Tuple *b)
{
    (void)block; (void)a; (void)b;
}

void __fastcall PogoFgPropagateCounts(tagFUNC *func)
{
    RegionPair *pair = (RegionPair *)tls_10880;
    while (pair) {
        tagBLOCK *b = pair->b;
        if (tls_107c4)
            PogoFgPropagateCountsRegion(func->graph, (tagBLOCK *)((char *)b + 4), (tagBLOCK *)((char *)b + 8), 1);
        tagARC *arc = FgAddArc(func, b, (tagBLOCK *)((char *)b + 4));
        (void)arc;
        pair = pair->next;
    }
    tagFLOWGRAPH *g = func->graph;
    PogoFgPropagateCountsRegion(g, (tagBLOCK *)((char *)g + 4), (tagBLOCK *)g, 0);
}

// @ 0x1020d3d0 open
// other: ignored-arcs initialization.
void __fastcall PogoFgInitIgnoredArcs(tagFUNC *func)
{
    (void)func;
}

// @ 0x1020dea0 open
// other: count bucket quicksort.
void __fastcall PogoFgQSortBuckets(tagPOGOCOUNTBUCKET *buckets, int low, int high)
{
    (void)buckets; (void)low; (void)high;
}

// @ 0x1020e0a0 exact
void __fastcall PogoFgRemoveRedundantExceptProbes(tagFUNC *func)
{
    tagBLOCK *b = func->graph->first;
    while (b) {
        int found = 0;
        Tuple *t = (Tuple *)b->first->next;
        Tuple *last = (Tuple *)b->last;
        while (t != last) {
            Tuple *next = t->next;
            if (t->kind == 0xe) {
                PogoCounts *counts = (PogoCounts *)t->field_28;
                if (counts && (counts->flags49 & 1))
                    found = 1;
            }
            if (t->kind == 0x14 && t->opcode == 0x58f && *(int *)((char *)t->field_28 + 4) == 4 && found)
                Tuple::Unlink(t);
            t = next;
        }
        b = b->next;
    }
}
