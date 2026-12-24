// build: ltcg
// Counts for the blocks of a region that never ran itself, worked out from how often it is entered and the
// probabilities of its branches.
#include "flow_counts.h"

__declspec(thread) ThreadBlock tls_0;
typedef unsigned __int64 BitWord;
extern BitWord BIT_masks[64];
struct tagBV {
    BitWord *words;
};
struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextOut;
    tagGRAPHEDGE *nextIn;                               // 0x4
    tagGRAPHNODE *source;                               // 0x8
    tagGRAPHNODE *sink;                                 // 0xc
};
struct tagGRAPHNODE {
    char field_0[0xc];
    tagGRAPHEDGE *outgoing;                             // 0xc
};
CHECKED_READ(number)

// These are marked in other files; the linker needs to see here which registers they leave alone.
__declspec(noinline) void FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *first = block->succs;
    tagARC *second = first->nextSucc;
    *taken = first;
    tagBLOCK *to = second->to;
    *notTaken = second;
    if (to != block->next) {
        *taken = second;
        *notTaken = first;
    }
}
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *source, tagGRAPHNODE *sink)
{
    for (tagGRAPHEDGE *edge = source->outgoing; edge; edge = edge->nextOut)
        if (edge->sink == sink)
            return edge;
    return 0;
}
__declspec(noinline) unsigned char FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}
__declspec(noinline) __int64 PogoFgBackArcCount(tagARC *arc)
{
    tagBLOCK *block = arc->from;
    Tuple *last = block->last->prev;
    if (IsConditional(last)) {
        tagPROBEINFO *probe = last->probe;
        if (last->label->symbol->label->block == arc->to)
            return probe->taken;
        return probe->notTaken;
    }
    __int64 count = 0;
    for (tagARC *in = block->preds; in; in = in->nextPred) {
        if (in->from->last->prev->kind == KIND_SWITCH)
            count += in->count;
        else
            count += PogoFgBackArcCount(in);
    }
    return count;
}

// `share` is in units of 1/100000000; the result is rounded.
static __forceinline __int64 Share(__int64 share, __int64 count)
{
    return (share * count / 10000000 + 5) / 10;
}
static __forceinline bool IsTwoWay(Tuple *t) { return IsConditional(t) && t->opcode != OP_JUMP_IF; }

// Without `last` everything from `first` on is counted, and `count` is that of `first`; otherwise `count` is what leaves
// the region through its last block or its loops.
// The original goes from the first case straight into the middle of the loop, past the test for the end, and has no
// `known`: that is a jump in the source, which this project does not write. With one the entry and the constant that
// stays on the x87 stack are the original's; the note says what is left then.
// @ 0x1020c430 open 98% other: only the entry into the middle of the loop is wrong: with a jump there (tried outside src, not allowed here) 41 lines differ, 18 with the padding forced as well: the registers of `entered` (first case) and `number`, two instruction orders and a frame 4 bytes too large. The flow graph has a loop with two entries, which loops and ifs cannot give without a flag or a second copy of the code, and no flag can work: the pass that sends a jump past a test it knows (GoptConstantFoldCompareBlk) leaves out jumps from outside a loop to a test in it, and jumps back; in a small file the same flag goes away in front of straight code and stays at the top of a loop (int, bool, switch, pointer; block set before the first if or after it: 1796 to 1805 bytes); a copy of the count in front of the loop is not merged (1948 to 2006 bytes)
void PogoFgGenCountsRegion(tagBLOCK *first, tagBLOCK *last, __int64 entered)
{
    tagARC *taken, *notTaken;                           // shared by the three places that ask for them, as the frame shows
    int exits;
    int limit;
    __int64 remaining, count;
    int known;                                          // `count` is that of the block to look at next
    if (!last) {
        exits = -1;
        count = entered;
        remaining = entered;
        known = 1;
    } else {
        limit = first->number;
        tagBLOCK *boundary = 0;
        for (tagBLOCK *block = first; block != last; block = block->next) {
            for (tagARC *arc = block->preds; arc; arc = arc->nextPred) {
                if (!arc->counted) {
                    int number = Read_number(block);
                    tagBLOCK *from = arc->from;
                    int source = from->number;
                    if (block->number <= source && FbvTestBit((tagBV *)from->dominators, number) && source > limit) {
                        boundary = arc->from;
                        limit = boundary->number;
                    }
                }
            }
        }
        if (!boundary) {
            boundary = last;
            limit = last->number;
        }
        exits = 0;
        for (tagBLOCK *block = first; block != boundary; block = block->next) {
            if (IsTwoWay(block->last->prev)) {
                FgTakenNotTaken(block, &taken, &notTaken);
                if (taken->to->number > limit)
                    exits++;
            }
        }
        Tuple *branch = boundary->last->prev;
        if (IsTwoWay(branch)) {
            tagPROBEINFO *probe = branch->probe;
            if (probe->notTaken)
                exits++;
        }
        if (!exits)
            remaining = 0;
        else
            remaining = entered;
        known = 0;
    }
    for (tagBLOCK *block = first; known || block; block = block->next) {
        if (known) {
            known = 0;
        } else {
            count = 0;
            int back = 0;
            for (tagARC *arc = block->preds; arc; arc = arc->nextPred) {
                if (arc->counted) {
                    count += arc->count;
                } else if (arc->from->flags & 1) {
                    back++;
                    arc->count = PogoFgBackArcCount(arc);
                }
            }
            if (back) {
                Tuple *head = block->first->next;
                __int64 *trips = (__int64 *)head->field_38;
                __int64 more;
                if (*trips <= 100000000) {
                    more = 0;
                } else {
                    more = Share(*trips, count) - count;
                    if (more < 0)
                        State()->inconsistent = 1;
                }
                count += more;
                head->field_38 = 0;
            }
        }
        block->count = count;
        block->counted = 1;
        Tuple *t = block->first;
        while ((t = t->next) != block->last) {
            if (t->flags & TUPLE_IS_INSTR) {
                tagPROBEINFO *probe = t->probe;
                if (probe && probe->kind == PROBE_INTRINSIC) {
                    __int64 calls = Share(probe->defaultCount, count);
                    count -= calls;
                    probe->notTaken = calls;
                }
            }
        }
        Tuple *branch = block->last->prev;
        if (Read_opcode(branch) == OP_JUMP_IF) {
            if (block->succs && !block->succs->nextSucc) {
                notTaken = block->succs;
            } else {
                FgTakenNotTaken(block, &taken, &notTaken);
                taken->count = count;
                taken->counted = 1;
            }
            notTaken->count = 0;
            notTaken->counted = 1;
        } else if (IsConditional(branch)) {
            tagPROBEINFO *probe = branch->probe;
            FgTakenNotTaken(block, &taken, &notTaken);
            if (taken->to->number > limit) {
                if (--exits == 0) {
                    taken->count = remaining;
                    taken->counted = 1;
                }
            } else if (notTaken->to->number > limit && probe->notTaken) {
                exits = 0;
                taken->count = count - remaining;
                taken->counted = 1;
            }
            __int64 part;
            if (taken->counted) {
                part = taken->count;
            } else {
                __int64 times = probe->taken;
                __int64 all = times + probe->notTaken;
                if (all == 0)
                    part = 0;
                else
                    part = (__int64)((double)times * 10.0 / (double)all * (double)count / 10.0);
            }
            taken->count = part;
            count -= part;
            probe->taken = part;
            notTaken->count = count;
            probe->notTaken = count;
            notTaken->counted = 1;
            taken->counted = 1;
            if (taken->to->number > limit)
                remaining -= part;
            else if (notTaken->to->number > limit)
                remaining -= count;
        } else if (branch->kind == KIND_SWITCH) {
            Tuple *def = branch->condition;
            tagPROBEINFO *probe = branch->probe;
            int live = 0;
            if (def && probe->defaultProbability)
                live = 1;
            for (SwitchCase *c = branch->cases; c; c = c->next)
                if (c->counts->probability)
                    live++;
            __int64 left = count;
            if (def) {
                tagARC *arc = FindArc(block, def->block);
                __int64 part = Share(probe->defaultProbability, count);
                left -= part;
                if (probe->defaultProbability)
                    live--;
                arc->count = part;
                arc->counted = 1;
            }
            for (SwitchCase *c = branch->cases; c; c = c->next) {
                CaseCounts *counts = c->counts;
                tagBLOCK *to = c->label->block;
                tagARC *arc = FindArc(block, to);
                while (arc->counted || arc->to != to)
                    arc = arc->nextSucc;
                __int64 part;
                if (counts->probability) {
                    if (live == 1)
                        part = left;
                    else
                        part = Share(counts->probability, count);
                    left -= part;
                    live--;
                } else {
                    part = 0;
                }
                arc->count = part;
                arc->counted = 1;
            }
        } else {
            tagARC *arc = block->succs;
            if (arc) {
                arc->count = count;
                arc->counted = 1;
            }
        }
        if (block == last)
            break;
    }
}
