// build: ltcg
// The regions between two pragmas whose counts are scaled: finding them, and giving them the counts around them.
#include "flow_counts.h"
#include "context.h"

void PogoFgPropagateCountsRegion(tagFLOWGRAPH *, tagBLOCK *, tagBLOCK *, int);
void PogoFgGenCountsRegion(tagBLOCK *, tagBLOCK *, __int64);
void PogoFgConnectScaleBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
void FgWeightFlowGraph(tagFUNC *);
void FgDeleteBlock(tagFUNC *, tagBLOCK *);
void PogoFgScaleRegion(tagFUNC *, tagBLOCK *, tagBLOCK *);

// Marked in another file; the linker needs to see here which registers it leaves alone.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to)
{
    for (tagARC *arc = ((tagBLOCK *)from)->succs; arc; arc = arc->nextOut)
        if (arc->destination == (tagBLOCK *)to)
            return (tagGRAPHEDGE *)arc;
    return 0;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

__declspec(noinline) void FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *first = block->succs;
    tagARC *second = first->nextOut;
    *taken = first;
    tagBLOCK *to = second->destination;
    *notTaken = second;
    if (to != block->next) {
        *taken = second;
        *notTaken = first;
    }
}

// Cuts the region that `start` opens at the end of `block` out of the graph and puts it into the list of regions.
// Returns the block that took its place.
// @ 0x1020cef0 forced frame align on; reg t362 eax; order 9 6 < 8; order 9 7 < 8
tagBLOCK *PogoFgGetScaleRegion(tagFUNC *func, tagBLOCK *block, Tuple *start, int wantFirst)
{
    int number = block->number;
    if (((int *&)tlsContext.tls_10870)[number + 1])
        return block->next;
    ScaleRegion *region = (ScaleRegion *)getmem(8, sizeof(ScaleRegion));
    region->next = ((ScaleRegion *&)tlsContext.tls_10880);
    region->first = block->next;
    ((ScaleRegion *&)tlsContext.tls_10880) = region;
    ((int *&)tlsContext.tls_10870)[number + 1] = 1;
    DeleteArc(func, block->succs);
    for (;;) {
        block = block->next;
        Tuple *t = Tuple::FindNextInstrBB(block->first);
        if (t && IsProbe(t, PROBE_REGION_END)) {
            if (t->probe->id == start->probe->id)
                break;
            Tuple::Remove(t, 0);
        }
        for (;;) {
            Tuple *last = block->last->prev;
            if (!IsProbe(last, PROBE_REGION_START))
                break;
            if (tlsContext.tls_1075c) {
                Tuple::Remove(last, 0);
                break;
            }
            block = PogoFgGetScaleRegion(func, block, last, 0);
        }
    }
    ((int *&)tlsContext.tls_10870)[block->number] = 1;
    region->last = block->prev;
    DeleteArc(func, block->preds);
    if (wantFirst)
        block = region->first;
    return block;
}

static __forceinline bool HasCountedSucc(tagBLOCK *block)
{
    for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
        if (!(arc->flags & ARC_IGNORED))
            return true;
    return false;
}

// Scales the counts of all regions, then ties each region into the graph again with the counts of its ends.
// @ 0x1020e4b0 forced frame align on
void PogoFgScaleCountsPropagation(tagFUNC *func)
{
    ScaleRegion *done = 0;
    for (ScaleRegion *rest = ((ScaleRegion *&)tlsContext.tls_10880); rest;) {
        ScaleRegion *region = rest;
        tagBLOCK *before = region->first->prev;
        tagBLOCK *after = region->last->next;
        DeleteArc(func, FindArc(before, after));
        PogoFgScaleRegion(func, before, after);
        rest = rest->next;
        region->next = done;
        done = region;
    }
    for (; done; done = done->next) {
        tagBLOCK *before = done->first->prev;
        tagBLOCK *after = done->last->next;
        tagARC *arc = FgAddArc(func, before, done->first);
        arc->count = before->count;
        arc->counted = 1;
        if (HasCountedSucc(done->last)) {
            tagPROBEINFO *probe = done->last->last->prev->probe;
            tagARC *out = FgAddArc(func, done->last, after);
            out->count = probe->branch.notTaken;
            out->counted = 1;
        } else {
            tagARC *out = FgAddArc(func, done->last, after);
            out->count = after->count;
            out->counted = 1;
        }
    }
    tlsContext.flakyCounts = 1;
}

// The same for counts that are probabilities: each region starts from the count of the block before it.
// @ 0x1020e320 forced conv ?PogoFgPropagateCountsRegion@@YIXPAUtagFLOWGRAPH@@PAUtagBLOCK@@1H@Z dead=0; frame align on; reg t384 eax
void PogoFgScaleCountsProbability(tagFUNC *func)
{
    for (ScaleRegion *region = ((ScaleRegion *&)tlsContext.tls_10880); region; region = region->next) {
        tagBLOCK *before = region->first->prev;
        __assume(before != 0);
        DeleteArc(func, FindArc(before, region->last->next));
    }
    tagBLOCK *previousEnd = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (!((int *&)tlsContext.tls_10870)[block->number])
            continue;
        tagBLOCK *start = block;
        Tuple *open = block->first->prev;
        if (previousEnd) {
            if (block->number == previousEnd->number + 3) {
                PogoFgPropagateCountsRegion(func->graph, previousEnd, block, 1);
            } else if (!previousEnd->next->counted) {
                tagARC *arc = FindArc(previousEnd, previousEnd->next);
                previousEnd->next->counted = 1;
                previousEnd->next->count = arc->count;
                tagARC *out = previousEnd->next->succs;
                out->counted = 1;
                out->count = arc->count;
            }
        }
        tagBLOCK *end = block;
        Tuple *close;
        while (close = end->first->next, !IsProbe(close, PROBE_REGION_END))
            end = end->next;
        Tuple::Remove(open, 0);
        Tuple::Remove(close, 0);
        ((int *&)tlsContext.tls_10870)[block->number] = 0;
        ((int *&)tlsContext.tls_10870)[end->number] = 0;
        block = block->prev;
        end = end->prev;
        PogoFgConnectScaleBlock(func, block, start);
        PogoFgConnectScaleBlock(func, end, end->next);
        PogoFgGenCountsRegion(block->next, end, block->count);
        previousEnd = end;
    }
}

// Not marked: the arguments are not the same everywhere.
tagBLOCK *CutScaleRegion(tagFUNC *func, tagBLOCK *block, Tuple *start)
{
    return PogoFgGetScaleRegion(func, block, start, 1);
}

static __forceinline __int64 Scaled(__int64 count, __int64 scale) { return count * scale / 100000000; }
CHECKED_READ(count)
// The assertion after the read keeps the block in a register.
static __forceinline tagBLOCK *BlockOf(Tuple *t)
{
    tagBLOCK *block = t->blockOf;
    __assume(t != 0);
    return block;
}
static __forceinline tagARC *NextArcTo(tagBLOCK *block, Tuple *label)
{
    Tuple *target = Tuple::FindPrev(label, KIND_BLOCK);
    tagARC *arc;
    for (arc = block->succs; arc; arc = arc->nextOut)
        if (!(arc->flags & ARC_SEEN) && arc->destination == BlockOf(target))
            break;
    arc->flags |= ARC_SEEN;
    return arc;
}

// Gives the blocks from `first` to `last`, which the profile never saw running, the counts that c2 guesses without a
// profile, scaled by `scale` in units of 1/100000000.
// @ 0x1020ab80 forced frame align pad; reg _t$1 edi
void PogoFgCreateScaledZeroCounts(tagFUNC *func, tagBLOCK *first, tagBLOCK *last, __int64 scale)
{
    tagBLOCK *graphFirst = func->graph->first;
    tagBLOCK *graphLast = func->graph->last;
    tagBLOCK *before = first->prev;
    if (before) {
        func->graph->first = FgSplitBlock(func, before, first->first);
        func->graph->first->number = 0;
        FgAddArc(func, func->graph->first, first);
        func->graph->first->prev = 0;
    } else {
        func->graph->first = first;
    }
    tagBLOCK *after = last->next;
    if (after) {
        func->graph->last = FgSplitBlock(func, last, after->first);
        func->graph->last->number = after->number;
        FgAddArc(func, last, func->graph->last);
        func->graph->last->next = 0;
    } else {
        func->graph->last = last;
    }
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        block->counted = 0;
        for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
            arc->counted = 0;
    }
    int saved = tlsContext.countsOnly;
    tlsContext.countsOnly = 0;
    FgWeightFlowGraph(func);
    tlsContext.countsOnly = saved;
    if (before) {
        func->graph->first->prev = before;
        FgDeleteBlock(func, func->graph->first);
    }
    func->graph->first = graphFirst;
    if (after) {
        func->graph->last->next = after;
        FgDeleteBlock(func, func->graph->last);
    }
    func->graph->last = graphLast;

    tagBLOCK *end = last->next;
    for (tagBLOCK *block = first; block != end; block = block->next) {
        block->count = Scaled(Read_count(block), scale);
        for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
            arc->count = Scaled(scale, arc->count);
        Tuple *t = block->last->prev;
        if (t->kind == KIND_BRANCH && MayFallThrough(t) && t->opcode != OP_JUMP_IF) {
            tagPROBEINFO *probe = t->probe;
            tagARC *taken;
            tagARC *notTaken;
            FgTakenNotTaken(block, &taken, &notTaken);
            probe->branch.taken = taken->count;
            probe->branch.notTaken = notTaken->count;
        } else if (t->kind == KIND_SWITCH) {
            for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
                arc->flags &= ~ARC_SEEN;
            for (SwitchCase *item = (SwitchCase *)t->cases; item; item = item->next)
                item->counts->probability = NextArcTo(block, item->label)->count;
            if (t->condition_3c)
                t->probe->value.defaultProbability = NextArcTo(block, t->condition_3c)->count;
        }
    }
}
