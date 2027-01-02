// build: ltcg
// Working out the counts that no probe gives: what comes into a block is what leaves it.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
int PogoFgFixInfiniteLoops(tagBLOCK *, tagBLOCK *);

// The blocks still to look at, in a ring; no block stands in it twice.
static __forceinline void Enqueue(tagBLOCK **queue, unsigned size, unsigned &tail, int *queued, tagBLOCK *block)
{
    if (!queued[block->number]) {
        queue[tail] = block;
        tail = (tail + 1) % size;
        queued[block->number] = 1;
    }
}

// An arc cannot run less than never. That is an error in the counts, unless they are known not to add up.
static __forceinline void CheckArc(tagARC *arc, int ignored)
{
    if (arc->count < 0) {
        if (!tlsContext.flakyCounts && !tlsContext.dummyFlow && !tlsContext.splitCall && !ignored &&
            (!tlsContext.func || !(tlsContext.func->flags & 0x8000) || !PogoIncrementalAllowed))
            tlsContext.badCounts = 1;
        arc->count = 0;
    }
}

// Goes on until nothing more follows for the blocks from `first` to `last`.
// The linker takes the stack to be 8-aligned here, as in a function whose callers all keep it so: the 8 bytes the sums are
// first copied from stand on a multiple of 8, with 4 unused bytes above them. c2force's `frame align pad` does that but
// also makes the whole frame 4 bytes larger, which the original does not. With `prio _hasOut$1 59` and a c2force changed
// to leave the frame's size alone, the function is byte-exact.
// @ 0x1020d7c0 forced prio _hasOut$1 59; frame align pad-callee
void PogoFgPropagateCountsRegion(tagFLOWGRAPH *, tagBLOCK *first, tagBLOCK *last, int keepLoops)
{
    unsigned size = last->number - first->number + 2;
    int *queued = (int *)getmem(8, tlsContext.blockCount * sizeof(int));
    tagBLOCK **queue = (tagBLOCK **)getmem(8, size * sizeof(tagBLOCK *));
    __int64 sumOut, sumIn;
    int unknownOut, unknownIn;
    tagARC *arcOut, *arcIn;
    do {
        tagBLOCK *end = last->next;
        unsigned head = 0;
        unsigned tail = 0;
        for (tagBLOCK *block = first; block != end; block = block->next) {
            if (!block->preds && !block->counted && block != first && !((int *&)tlsContext.tls_10870)[block->number]) {
                block->count = 0;
                block->counted = 1;
            }
            if (block->counted)
                Enqueue(queue, size, tail, queued, block);
            for (tagARC *arc = block->succs; arc; arc = arc->nextOut) {
                if (arc->counted) {
                    tagBLOCK *to = arc->destination;
                    if (!to->counted)
                        Enqueue(queue, size, tail, queued, to);
                    Enqueue(queue, size, tail, queued, block);
                }
            }
        }
        while (head != tail) {
            tagBLOCK *block = queue[head];
            head = (head + 1) % size;
            int number = block->number;
            queued[number] = 0;
            int ignoredOut = 0;
            int hasOut = 0;
            tagARC *arc = block->succs;
            if (arc) {
                unknownOut = 0;
                sumOut = 0;
                for (; arc; arc = arc->nextOut) {
                    if (arc->flags & ARC_IGNORED) {
                        ignoredOut = 1;
                    } else {
                        hasOut = 1;
                        if (!arc->counted) {
                            unknownOut++;
                            arcOut = arc;
                        } else {
                            sumOut += arc->count;
                        }
                    }
                }
            }
            int ignoredIn = 0;
            int hasIn = 0;
            arc = block->preds;
            if (arc) {
                unknownIn = 0;
                sumIn = 0;
                for (; arc; arc = arc->nextIn) {
                    if (arc->flags & ARC_IGNORED) {
                        ignoredIn = 1;
                    } else {
                        hasIn = 1;
                        if (!arc->counted) {
                            unknownIn++;
                            arcIn = arc;
                        } else {
                            sumIn += arc->count;
                        }
                    }
                }
            }
            if (!block->counted) {
                if (hasIn && !unknownIn) {
                    block->count = sumIn;
                    block->counted = 1;
                    Enqueue(queue, size, tail, queued, block);
                } else if (hasOut && !unknownOut) {
                    if (tlsContext.tls_1086c[number])
                        sumOut += tlsContext.tls_10878[number];
                    block->count = sumOut;
                    block->counted = 1;
                    Enqueue(queue, size, tail, queued, block);
                }
            }
            if (block->counted) {
                if (hasIn && unknownIn == 1) {
                    arcIn->counted = 1;
                    arcIn->count = block->count - sumIn;
                    unknownIn = 0;
                    CheckArc(arcIn, ignoredOut);
                    Enqueue(queue, size, tail, queued, arcIn->source);
                }
                if (hasOut && unknownOut == 1) {
                    __int64 count;
                    if (tlsContext.tls_1086c[number])
                        count = block->count - tlsContext.tls_10878[number];
                    else if (tlsContext.blockEntered[number])
                        count = tlsContext.blockLeft[number];
                    else
                        count = block->count;
                    arcOut->counted = 1;
                    arcOut->count = count - sumOut;
                    unknownOut = 0;
                    CheckArc(arcOut, ignoredIn);
                    Enqueue(queue, size, tail, queued, arcOut->destination);
                }
            }
        }
    } while (!keepLoops && PogoFgFixInfiniteLoops(first, last));
}
