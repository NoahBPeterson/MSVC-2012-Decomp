// build: ltcg
// What the profile counted at the two ways out of a block that ends in a branch.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
enum POGOBRANCHSTATUS { BRANCH_NORMAL, BRANCH_REVERSED, BRANCH_NEVER_TAKEN, BRANCH_ALWAYS_TAKEN, BRANCH_DEAD };
POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *);
int PogoBranchInverted(Tuple *);
unsigned char FbvTestBit(struct tagBV *, unsigned long);

enum { COUNTS_KNOWN = 0x10, BACK_BRANCH = 0x80 };       // tagPROBEINFO::flags; the lowest two are the ways that never run

// These two are marked in other files; the linker needs to see here that they do not keep the addresses they get.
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
__declspec(noinline) int PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = ((ProbeCounters *)tlsContext.callsite)->values[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}

// A branch that goes back takes its second count from the arc that closes the loop, whichever way the branch was turned.
// @ 0x1020b9a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,21,22,23,24,25,26,27,20,28,29,30,31,32,33,34,35,36,37,38,40,39,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76; reg _sum$1#1 esi; reg _target$1 edx; cjoin _count _t$1; corder _firstDead$1 < _t$1 < _notTaken
void PogoFgGatherBranchCounts(tagBLOCK *block, Tuple *t, tagPROBEINFO *probe)
{
    tagARC *arc = block->succs;
    int number = block->number;
    if (!arc->nextOut) {
        Tuple *target = t->label_30;
        if (target->kind != 4 || target->symbol->symbolClass != 4)
            return;
        arc->count = probe->branch.notTaken;
        arc->counted = 1;
        tlsContext.tls_1086c[number] = 1;
        tlsContext.tls_10878[number] += probe->branch.taken;
        return;
    }
    tagARC *taken, *notTaken;
    int secondDead = 0;
    int firstDead = 0;
    tagARC *first, *second;
    FgTakenNotTaken(block, &taken, &notTaken);
    if (probe->branch.flags & COUNTS_KNOWN) {
        __int64 count = probe->branch.taken;
        second = notTaken;
        first = taken;
        notTaken->count = probe->branch.notTaken;
        notTaken->counted = 1;
        first->count = count;
        first->counted = 1;
    } else if (probe->branch.type == 5) {
        first = taken;
        second = notTaken;
        if (probe->branch.flags & 1) {
            first->count = 0;
            first->counted = 1;
            probe->branch.flags &= ~1;
        } else {
            second->count = 0;
            second->counted = 1;
            probe->branch.flags &= ~2;
        }
    } else {
        tagARC *other;
        if (probe->branch.flags & BACK_BRANCH) {
            for (other = block->preds; other; other = other->nextIn) {
                tagBLOCK *from = other->source;
                if (from->number > number && FbvTestBit((struct tagBV *)from->dominators, number) &&
                    block->loop == from->loop)
                    break;
            }
        } else {
            other = notTaken;
        }
        switch (PogoGetBranchStatus(probe)) {
        case BRANCH_NORMAL:
            if (PogoBranchInverted(t)) {
                first = other;
                second = taken;
            } else {
                first = taken;
                second = other;
            }
            break;
        case BRANCH_REVERSED:
            if (PogoBranchInverted(t)) {
                first = taken;
                second = other;
            } else {
                first = other;
                second = taken;
            }
            break;
        case BRANCH_NEVER_TAKEN:
            if (PogoBranchInverted(t)) {
                first = other;
                second = taken;
            } else {
                first = taken;
                second = other;
            }
            secondDead = 1;
            break;
        case BRANCH_ALWAYS_TAKEN:
            if (PogoBranchInverted(t)) {
                first = other;
                second = taken;
            } else {
                first = taken;
                second = other;
            }
            firstDead = 1;
            break;
        case BRANCH_DEAD:
            secondDead = 1;
            firstDead = 1;
            first = taken;
            second = other;
            break;
        default:
            tlsContext.badCounts = 1;
            return;
        }
        __int64 count;
        if (PogoGetProfileCount(probe->id + probe->branch.copy * 2, &count)) {
            first->count = count;
            first->counted = 1;
        } else if (firstDead) {
            first->count = 0;
            first->counted = 1;
        }
        if (PogoGetProfileCount(probe->id + (probe->branch.copy * 2 + 1), &count)) {
            second->count = count;
            second->counted = 1;
        } else if (secondDead && !firstDead) {
            second->count = 0;
            second->counted = 1;
        }
    }
    if (!first->counted || !second->counted)
        return;
    if (!block->counted) {
        __int64 total = first->count + second->count;
        if (tlsContext.tls_1086c[number])
            total += tlsContext.tls_10878[number];
        block->counted = 1;
        block->count = total;
    } else {
        __int64 sum = first->count + second->count;
        if (tlsContext.tls_1086c[number])
            sum += tlsContext.tls_10878[number];
        if (tlsContext.tls_107c4 && sum > 0)
            tlsContext.tls_10764 = 1;
        if (tlsContext.tls_10764) {
            if (sum <= block->count)
                return;
        } else if (sum == block->count) {
            return;
        }
        if (!PogoUsingSweepDataOrPGCSpaceOverflowed)
            tlsContext.badCounts = 1;
    }
}
