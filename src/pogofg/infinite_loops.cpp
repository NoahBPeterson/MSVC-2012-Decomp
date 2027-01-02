// build: ltcg
// Loops that the profile says were entered and never left.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
enum POGOBRANCHSTATUS { BRANCH_BOTH_WAYS, BRANCH_ALWAYS = 2, BRANCH_NEVER = 3, BRANCH_REMOVED = 4 };
POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *);

// Marked in another file; the linker needs to see here which registers it leaves alone.
__declspec(noinline) int PogoBranchStatusIsUncond(POGOBRANCHSTATUS status)
{
    return status == BRANCH_ALWAYS || status == BRANCH_NEVER;
}

// The blocks between `first` and `last` that still have no count are in loops that did not end: what comes in from
// outside is all there is to count, and nothing goes out. Returns whether something was filled in.
// @ 0x1020b0f0 exact
int PogoFgFixInfiniteLoops(tagBLOCK *first, tagBLOCK *last)
{
    int changed = 0;
    tagBLOCK *end = last->next;
    for (tagBLOCK *block = first; block != end; block = block->next) {
        if (block->counted)
            continue;
        tagARC *arc = block->succs;
        if (arc && !arc->nextOut && arc->destination == block) {
            __int64 count = 0;
            tagARC *self = 0;
            for (arc = block->preds; arc; arc = arc->nextIn) {
                if (arc->counted)
                    count += arc->count;
                else
                    self = arc;
            }
            self->counted = 1;
            block->counted = 1;
            block->count = count;
            self->count = 0;
            changed = 1;
            continue;
        }
        if (tlsContext.tls_1075c)
            continue;
        tagARC *back = 0;
        for (arc = block->preds; arc; arc = arc->nextIn) {
            if (block->number <= arc->source->number && !arc->counted) {
                if (back)
                    tlsContext.badCounts = 1;
                back = arc;
            }
        }
        if (!back)
            continue;
        tagBLOCK *stop = back->source->next;
        for (tagBLOCK *inner = block; inner != stop; inner = inner->next) {
            if (!WpaBUPass) {
                Tuple *branch = inner->last->prev;
                if (IsConditional(branch) && branch->opcode_u32 != OP_JUMP_IF &&
                    !(((CallGraphNode *)tlsContext.funcSymbol->node)->flags & 0x40000)) {
                    POGOBRANCHSTATUS status = PogoGetBranchStatus(branch->probe);
                    if (!PogoBranchStatusIsUncond(status) && status != BRANCH_REMOVED)
                        tlsContext.badCounts = 1;
                }
            }
            for (arc = inner->succs; arc; arc = arc->nextOut) {
                if (!arc->counted) {
                    arc->count = 0;
                    arc->counted = 1;
                    changed = 1;
                }
            }
            if (!inner->counted) {
                inner->count = 0;
                inner->counted = 1;
                changed = 1;
            }
        }
    }
    return changed;
}
