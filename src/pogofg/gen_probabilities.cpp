// build: ltcg
// Turns the counts of a function into probabilities, which stay true when c2 copies or moves code afterwards.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
struct tagPROBELABELINFO *PogoSetLabelInfo(Tuple *, __int64);
void PogoSetBranchProb(Tuple *);
void PogoFgInconsistencyAbort(tagFUNC *);

enum { BLOCK_REACHED = 1 };                             // tagBLOCK::flags
enum { OP_SWITCH = 0x550 };                             // Tuple::opcode
enum { ONE = 100000000 };                               // a probability is a number of these parts

// @ 0x1020cb20 forced frame align pad
void PogoFgGenProbabilities(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (!(block->flags & BLOCK_REACHED))
            continue;

        // The head of a loop gets the number of times that the loop runs each time it is entered.
        int entries = 0;
        int backEdges = 0;
        tagARC *entry = 0;
        for (tagARC *arc = block->preds; arc; arc = arc->nextIn) {
            if (arc->source->number >= block->number) {
                backEdges++;
            } else {
                entries++;
                entry = arc;
            }
        }
        if (backEdges > 0 && entries == 1) {
            Tuple *label = block->first->next;
            __int64 entered = entry->count;
            __int64 trips;
            if (!entered) {
                trips = 0;
            } else {
                if (block->count < entered && !tlsContext.dummyFlow && !PogoUsingSweepDataOrPGCSpaceOverflowed &&
                    !tlsContext.flakyCounts)
                    tlsContext.badCounts = 1;
                trips = block->count * ONE / entered;
            }
            PogoSetLabelInfo(label, trips);
        }

        __int64 count = block->count;
        if (!count)
            continue;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            tagPROBEINFO *probe = t->probe;
            if (!probe)
                continue;
            switch (probe->kind) {
            case PROBE_INTRINSIC: {
                __int64 part = probe->branch.notTaken * ONE / count;
                count -= probe->branch.notTaken;
                probe->value.defaultCount = part;
                break;
            }
            case PROBE_SWITCH:
            case PROBE_SWITCH_VALUES:
                if (t->kind != KIND_SWITCH)
                    t->probe = 0;
                break;
            }
            if (!count)
                break;
        }
        if (!count)
            continue;

        Tuple *last = block->last->prev;
        if (last->kind == KIND_BRANCH && MayFallThrough(last)) {
            if (last->opcode_u32 != OP_JUMP_IF)
                PogoSetBranchProb(last);
        } else if (last->opcode_u32 == OP_SWITCH) {
            __int64 left = ONE;
            tagPROBEINFO *probe = last->probe;
            if (tlsContext.dummyFlow) {
                count = *probe->value.totals;
                if (!count)
                    continue;
            } else if (*probe->value.totals != count) {
                tlsContext.badCounts = 1;
            }
            CaseCounts *likely = 0;
            if (last->condition_3c) {
                __int64 probability = probe->value.defaultCount * ONE / count;
                probe->value.defaultProbability = probability;
                left = ONE - probability;
            }
            for (SwitchCase *item = (SwitchCase *)last->cases; item; item = item->next) {
                CaseCounts *counts = item->counts;
                __int64 probability = counts->count * ONE / count;
                counts->probability = probability;
                if (probability) {
                    left -= probability;
                    likely = counts;
                }
            }
            // What the divisions lost goes to one of the targets.
            if (left > 0) {
                if (likely)
                    likely->probability += left;
                else
                    probe->value.defaultProbability += left;
            }
        }
    }
    tlsContext.tls_1075c = 1;
    if (tlsContext.badCounts)
        PogoFgInconsistencyAbort(func);
}
