// build: ltcg
// Reading the counters of the profile into the blocks, and checking that the counts add up.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
tagBLOCK *PogoFgGetScaleRegion(tagFUNC *, tagBLOCK *, Tuple *, int);
void PogoFgGatherSwitchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void PogoFgGatherBranchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void PogoFgGatherCallIntrinCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);

CHECKED_READ(probe)
CHECKED_READ(kind)

__declspec(noinline) int PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = ((ProbeCounters *)tlsContext.callsite)->values[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// What comes into a block and what leaves it must be the block's count, unless the counts are probabilities.
// @ 0x1020a4a0 exact
void PogoFgCheckCountsAux(tagFUNC *func, int probabilities)
{
    if (tlsContext.tls_10810) {
        for (tagBLOCK *block = func->graph->first; block; block = block->next) {
            if (!block->counted)
                tlsContext.badCounts = 1;
            for (tagARC *arc = block->succs; arc; arc = arc->nextSucc)
                if (!arc->counted)
                    tlsContext.badCounts = 1;
        }
        return;
    }
    int wrong = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int number = block->number;
        Tuple *t = Tuple::FindNextInstr(block->first);
        if (t) {
            tlsContext.line = t->line;
            if (t->line)
                tlsContext.sourceLine = t->line + func->firstLine;
        }
        if (!block->counted)
            tlsContext.badCounts = 1;
        if (block->count < 0)
            wrong = 1;
        __int64 sum = 0;
        int known = 0;
        for (tagARC *arc = block->preds; arc; arc = arc->nextPred) {
            if (!arc->counted)
                tlsContext.badCounts = 1;
            if (arc->count < 0)
                wrong = 1;
            if (arc->flags & ARC_IGNORED) {
                if (arc->count)
                    tlsContext.badCounts = 1;
            } else {
                known = 1;
            }
            sum += arc->count;
        }
        if (known) {
            __int64 rest = block->count - sum;
            if (rest < 0 && tlsContext.tls_107c4)
                tlsContext.tls_10764 = 1;
            if (rest && !probabilities && !(func->flags & 0x4a00000) && !tlsContext.tls_10764 &&
                !tlsContext.splitCall)
                wrong = 1;
        }
        known = 0;
        sum = 0;
        for (tagARC *arc = block->succs; arc; arc = arc->nextSucc) {
            if (!arc->counted)
                tlsContext.badCounts = 1;
            sum += arc->count;
            if (arc->flags & ARC_IGNORED) {
                if (arc->count)
                    tlsContext.badCounts = 1;
            } else {
                known = 1;
            }
        }
        if (known) {
            __int64 rest;
            if (tlsContext.tls_1086c[number])
                rest = block->count - tlsContext.tls_10878[number] - sum;
            else if (tlsContext.blockEntered[number])
                rest = tlsContext.blockLeft[number] - sum;
            else
                rest = block->count - sum;
            if (rest > 0 && tlsContext.tls_107c4)
                tlsContext.tls_10764 = 1;
            if (rest && !probabilities && !(func->flags & 0x4a00000) && !tlsContext.splitCall &&
                !tlsContext.tls_10764)
                wrong = 1;
        }
    }
    if (wrong && !PogoUsingSweepDataOrPGCSpaceOverflowed && (!(func->flags & 0x8000) || !PogoIncrementalAllowed))
        tlsContext.badCounts = 1;
}

// Gives the blocks and branches with a probe what the profile counted there. Returns whether there are regions whose
// counts are scaled.
// @ 0x1020bfa0 forced 0,1,49,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,47,48,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,50,51,52; slot _block$2 -12; slot _t$1 -16
int PogoFgGatherCounts(tagFUNC *func)
{
    int haveRegions = 0;
    __int64 count;
    ((ProbeCounters *&)tlsContext.callsite) = &(*(ProbeCounters *)tlsContext.ownSite);
    tagBLOCK *block = func->graph->first;
    PogoGetProfileCount(0, &count);
    block->count = count;
    block->counted = 1;
    for (block = func->graph->first; block; block = block->next) {
        Tuple *t = block->first->next;
        while (t != block->last) {
            tagPROBEINFO *probe;
            if ((t->flags & TUPLE_IS_INSTR) && (probe = t->probe) != 0) {
                ((ProbeCounters *&)tlsContext.callsite) = probe->counters;
                switch (probe->kind) {
                case PROBE_FIXED: {
                    count = t->probe->fixedCount;
                    if (0) { // the other counts of a block are read from the profile, and join here
                case 0:
                case 1:
                case PROBE_CALL:
                        if (!PogoGetProfileCount(t->probe->id, &count))
                            count = 0;
                    }
                    int number = block->number;
                    if (!block->counted && !tlsContext.tls_1086c[block->number]) {
                        block->count = count;
                        block->counted = 1;
                    } else if (block->counted) {
                        if (t->probe->field_18 & 2) {
                            if (count > block->count && !PogoUsingSweepDataOrPGCSpaceOverflowed)
                                tlsContext.badCounts = 1;
                        } else if (tlsContext.tls_1086c[block->number]) {
                            if (count > block->count - tlsContext.tls_10878[number] &&
                                !PogoUsingSweepDataOrPGCSpaceOverflowed)
                                tlsContext.badCounts = 1;
                        } else if (tlsContext.blockEntered[number]) {
                            if (count != tlsContext.blockLeft[block->number] && !PogoUsingSweepDataOrPGCSpaceOverflowed)
                                tlsContext.badCounts = 1;
                        }
                    }
                    break;
                }
                case PROBE_REGION_START:
                    if (!tlsContext.compilingInlinee) {
                        block = PogoFgGetScaleRegion(func, block, t, tlsContext.tls_107c4);
                        haveRegions = 1;
                        t = block->first->next;
                        continue;
                    }
                    break;
                case PROBE_INTRINSIC:
                    PogoFgGatherCallIntrinCounts(block, t, probe);
                    break;
                case PROBE_BRANCH:
                    PogoFgGatherBranchCounts(block, t, probe);
                    break;
                case PROBE_SWITCH:
                case PROBE_SWITCH_VALUES:
                    if (t->kind == KIND_SWITCH || t->opcode == 0x103)
                        PogoFgGatherSwitchCounts(block, t, probe);
                    break;
                }
            }
            t = t->next;
        }
    }
    return haveRegions;
}
