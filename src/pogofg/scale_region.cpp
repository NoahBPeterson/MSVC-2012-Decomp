// build: ltcg
// Scales the counts of a region of the flow graph so that they fit the count of the block before it.
#include "flow_counts.h"
#include "context.h"

void PogoFgCreateScaledZeroCounts(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);
void PogoFgCreateZeroCountProbabilities(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);

// Marked in other files; the linker needs to see here which registers they leave alone.
__declspec(noinline) __int64 PogoNonReturnCount(Tuple *first, Tuple *last)
{
    __int64 count = 0;
    for (Tuple *t = first; t != last->next; t = t->next)
        if (t->flags & TUPLE_IS_INSTR) {
            tagPROBEINFO *probe = t->probe;
            if (probe && probe->kind == PROBE_INTRINSIC && !probe->call.noProbes)
                count += probe->branch.notTaken;
        }
    return count;
}
__declspec(noinline) int PogoMdIntrinIsCall(unsigned short intrinsic)
{
    int n = intrinsic;
    return n == 0xd8 || n == 0xdb || n == 0x11e || n == 0x12b || (n > 0x150 && n <= 0x152);
}

CHECKED_READ(count)
CHECKED_READ(intrinsic)
CHECKED_READ(tls_10878)
CHECKED_READ(blockLeft)

// `count` times `to` / `from`, rounded.
static __forceinline __int64 Scale(__int64 count, __int64 to, __int64 from)
{
    return (__int64)(((double)count * ((double)to * 1000.0) / (double)from + 500.0) / 1000.0);
}

static __forceinline __int64 ScaleTo(__int64 *count, __int64 to, __int64 from)
{
    __int64 scaled = Scale(*count, to, from);
    *count = scaled;
    return scaled;
}

// Scales the counts of the blocks between `before` and `after`.
// @ 0x1020e5d0 forced order 17 10 < 11; speed off; counts entry=0 fill; frame align pad
void PogoFgScaleRegion(tagFUNC *func, tagBLOCK *before, tagBLOCK *after)
{
    __int64 to = before->count - PogoNonReturnCount(before->first, before->last);
    tagBLOCK *block = before->next;
    __int64 from = block->count;
    if (from == to)
        return;
    if (!from) {
        if (!tlsContext.tls_1075c)
            PogoFgCreateScaledZeroCounts(func, block, after->prev, to);
        else
            PogoFgCreateZeroCountProbabilities(func, block, after->prev, to);
        return;
    }
    for (; block != after; block = block->next) {
        block->count = Scale(Read_count(block), to, from);
        int number = block->number;
        if (tlsContext.tls_1086c[number])
            tlsContext.tls_10878[number] = Scale(Read_tls_10878(&tlsContext)[number], to, from);
        else if (tlsContext.blockEntered[number])
            tlsContext.blockLeft[number] = Scale(Read_blockLeft(&tlsContext)[number], to, from);
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->kind == KIND_CALL && t->probe && t->probe->call.filled) {
                tagPROBEINFO *probe = t->probe;
                probe->branch.notTaken = Scale(probe->branch.notTaken, to, from);
            } else if (t->kind == KIND_INTRINSIC && PogoMdIntrinIsCall(Read_intrinsic(t))) {
                tagPROBEINFO *probe = t->probe;
                probe->branch.notTaken = Scale(probe->branch.notTaken, to, from);
            } else if (t->kind == KIND_SWITCH) {
                tagPROBEINFO *probe = t->probe;
                if (probe->value.kind == SWITCH_CASES_ONLY)
                    continue;
                __int64 total = ScaleTo(&probe->value.defaultCount, to, from);
                for (SwitchCase *item = (SwitchCase *)t->cases; item; item = item->next) {
                    item->counts->count = Scale(item->counts->count, to, from);
                    total += item->counts->count;
                }
                *probe->value.totals = total;
                for (unsigned i = 0; i < *probe->value.count; i++) {
                    __int64 *counts = *probe->value.counts;
                    counts[i] = Scale(counts[i], to, from);
                }
            } else if (t->kind == KIND_BRANCH && MayFallThrough(t) && t->opcode != OP_JUMP_IF) {
                tagPROBEINFO *probe = t->probe;
                probe->branch.taken = Scale(probe->branch.taken, to, from);
                probe->branch.notTaken = Scale(probe->branch.notTaken, to, from);
            }
        }
        for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
            arc->count = Scale(arc->count, to, from);
    }
}
