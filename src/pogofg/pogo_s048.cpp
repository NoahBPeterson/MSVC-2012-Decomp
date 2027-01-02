// Profile-guided flow-graph fixes and count propagation (pogofg.obj).
#include "fleet/pogofg_s048.h"
#include "context.h"

// Whether two conditional branches can share a tail.
// @ 0x1020ed50 exact
int __fastcall PogoFgTailMergeCondBranch(Tuple *tuple)
{
    PogoCounts *c = ((PogoTuple *)tuple)->counts;
    return c && (__int64)c->pairA < (__int64)c->pairC;
}

// Adjust the two counts of an inverted loop.
// @ 0x1020b410 exact
void __fastcall PogoFgFixLoopInversion(Tuple *first, Tuple *second)
{
    PogoTuple *a = (PogoTuple *)first, *b = (PogoTuple *)second;
    PogoCounts *ac = a->counts, *bc = b->counts;
    ac->pairC += bc->pairA;
    ac->pairA += bc->pairC;
}

// Choose between the two ways of scaling the counts.
// @ 0x1020e2f0 exact
void __fastcall PogoFgScaleCounts(tagFUNC *func)
{
    if (tlsContext.tls_107c4)
        PogoFgScaleCountsPropagation(func);
    else
        PogoFgScaleCountsProbability(func);
}

// Check the checksum stored in a function, computing it on first use.
// @ 0x1020aa70 exact
long __fastcall PogoFgComputeChecksum(tagFUNC *func)
{
    if (func->checksum)
        return func->checksum;
    unsigned value = PogoFgComputeChecksumHelper(0, (Tuple *)func->graph->first->first);
    func->checksum = value ? value : 0xffffffff;
    return func->checksum;
}

// Connect a scale block to its successor.
// @ 0x1020ab30 forced frame align pad
void __fastcall PogoFgConnectScaleBlock(tagFUNC *func, tagBLOCK *from, tagBLOCK *to)
{
    // The two halves are addressed separately but tested as one 64-bit value.
    union { __int64 all; struct { unsigned lo, hi; } half; } count;
    count.all = -1;
    if (from->scaleFlag) {
        count.half.lo = from->arcLo;
        count.half.hi = from->arcHi;
    }
    tagARC *arc = FgAddArc(func, from, to);
    if (count.all != -1) {
        // The original sets this flag with a byte write.
        *(unsigned char *)&arc->field_20 = 1;
        arc->countLo = count.half.lo;
        arc->countHi = count.half.hi;
    }
}

// Expand the flow graph for scope-exit and exception flow.
// @ 0x1020b0a0 forced frame align pad
// regalloc: the original saves ecx on the stack; ours keeps func in esi.
int __fastcall PogoFgExpandFlow(tagFUNC *func)
{
    int seh = 0;
    if (FuncHasScopeExitFlow(func))
        FgFixScopeGotoFlow(func);
    if (func->flags & 0x4000000)
        seh = PogoFgSimulateSEHFlow(func);
    if (func->flags & 0xa00000)
        PogoFgSimulateEHFlow(func);
    return seh;
}

void __fastcall PogoFgSimulateEHFlow(tagFUNC *func);
// Find or create a count bucket for the given (low, high) pair.
// @ 0x1020ce90 exact
// The count pair is passed by value and hashed by its low byte.
tagPOGOCOUNTBUCKET *__fastcall PogoFgGetCountBucket(
    tagPOGOCOUNTBUCKET **table, tagPOGOCOUNTBUCKET *base,
    __int64 value, int *counter)
{
    union { __int64 all; int half[2]; } split;
    split.all = value;
    int low = split.half[0];
    int high = split.half[1];
    int hash = (unsigned char)low;
    tagPOGOCOUNTBUCKET *entry = table[hash];
    tagPOGOCOUNTBUCKET *head = entry;
    while (entry && (entry->value != low || entry->field_4 != high))
        entry = entry->next;
    if (entry)
        return entry;
    int index = *counter;
    tagPOGOCOUNTBUCKET *slot = (tagPOGOCOUNTBUCKET *)((char *)base + index * 16);
    ++*counter;
    slot->next = head;
    slot->value = low;
    slot->field_4 = high;
    table[hash] = slot;
    return slot;
}

// Split a 64-bit-count block, copying the count to the new block.
// @ 0x1020d180 exact
tagBLOCK *__fastcall PogoFgI64SplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *tuple)
{
    tagBLOCK *b = FgSplitBlock(func, block, tuple);
    int count = block->succs_int;
    b->succs_int = count;
    block->succs_int = 0;
    tagBLOCK *cur = b->succs_int ? (tagBLOCK *)b->succs_int : 0;
    for (; cur; cur = (tagBLOCK *)cur->next)
        *(tagBLOCK **)&cur->incoming = b;
    FgAddArc(func, block, b);
    return b;
}

// Can a tail call be represented by a return?
// @ 0x1020a1b0 exact
int __fastcall PogoFgAllowTRE(Tuple *tuple)
{
    PogoTuple *t = (PogoTuple *)tuple;
    PogoCounts *counts = t->counts;
    if (!counts)
        return 0;
    __int64 count;
    ((int &)tlsContext.callsite) = *(int *)counts;
    if (!PogoGetCallInfoCount((tagPROBEINFO *)counts, POGOCALLPROBETYPES_ZERO, &count)) {
        PogoPrint(0x7f, "WRN:\tTail recursion elimination suppressed for call number %d\n", *(int *)((char *)counts + 8));
        return 0;
    }
    return 1;
}

// The kind goes through an asserted value: c2 gives it a register of its own, which `t` then avoids, and folds the
// read into the compare afterwards. The assertion is invented.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind != 0);
    return kind;
}

// Forget the probability mode: clear the scale word of every label.
// @ 0x1020af50 exact
void __fastcall PogoFgDisengageProbabilityMode(tagFUNC *func)
{
    Tuple *t = func->graph->first->first;
    while (t) {
        if (KindOf(t) == KIND_LABEL)
            t->field_38 = 0;
        t = t->next;
    }
    tlsContext.tls_1075c = 0;
}

// @ 0x1020a210 forced frame align pad
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *func)
{
    tlsContext.badCounts = 0;
    if (!tlsContext.countsOnly || tlsContext.rebuilding)
        return 0;
    return PogoFgAnnotationPropagation(func);
}

// Does the checksum recorded in the Pogo database match this function?
// @ 0x1020f6a0 exact
int __fastcall PogoReadFG(tagFUNC *func)
{
    unsigned expected = PogoDbReadFunctionChecksum(((int &)tlsContext.tls_10814));
    unsigned actual = PogoFgComputeChecksum(func);
    return expected == actual;
}
