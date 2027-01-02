// build: ltcg
// The counts of branches: what an arc or a function ran, and what moves when branches are changed.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<wchar_t *, ValidateNoWorkerWrite> PogoLogFilename;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;

// The next ones are marked in other files; the linker needs to see here which registers they leave alone.
__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
__declspec(noinline) Tuple *Tuple::FindNextLabelOrInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}
__declspec(noinline) int PogoCollectStatistics()
{
    return PogoLogFilename || (((Options *)tlsContext.module)->flags & 2);
}

// How often the arc ran that leaves `block`, which has a branch or a switch at its end.
// @ 0x1020a070 exact
__int64 PogoFgAirlockCount(tagARC *arc, tagBLOCK *block)
{
    Tuple *last = Tuple::FindPrevInstrBB(block->last);
    if (IsJump(last))
        return block->count;
    if (IsConditional(last)) {
        if (last->opcode == OP_JUMP_IF)
            return block->count;
        tagPROBEINFO *probe = last->probe;
        return FgIsTakenArc(arc, block) ? probe->branch.taken : probe->branch.notTaken;
    }
    tagPROBEINFO *probe = last->probe;
    if (!probe)
        return arc->count;
    __int64 count = 0;
    Tuple *other = Tuple::FindPrev(last->condition_3c, KIND_BLOCK);
    tagBLOCK *to = arc->destination;
    if (to == other->bb)
        count = probe->value.defaultCount;
    for (SwitchCase *item = (SwitchCase *)last->cases; item; item = item->next)
        if (to == Tuple::FindPrev(item->label, KIND_BLOCK)->bb)
            count += item->counts->count;
    return count;
}

// The number of instructions the function ran, without jumps to the next instruction or to another function.
// @ 0x1020af90 exact
__int64 PogoFgDynamicInstrCount(tagFUNC *func)
{
    if (!PogoCollectStatistics())
        return 0;
    __int64 count = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR) || t->kind == KIND_PRAGMA)
                continue;
            if (t->kind == KIND_BRANCH && (t->flags & TUPLE_FLAG_8))
                continue;
            if (IsJump(t) && Tuple::HasBranchLabel(t)) {
                Tuple *next = Tuple::FindNextLabelOrInstr(t);
                if (next && next->kind == KIND_LABEL && t->label_30->symbol->label == next)
                    continue;
                if (t->label_30->symbol->label->next->kind == 0x18)
                    continue;
            }
            count += block->count;
        }
    }
    return count;
}

// `branch` now jumps where a chain of branches to `target` went (`chain`), or over the branch `target`.
// @ 0x1020b300 exact
void PogoFgFixJccToJcc(Tuple *branch, Tuple *target, int chain)
{
    tagPROBEINFO *probe = branch->probe;
    if (chain) {
        do {
            Tuple *label = branch->label_30->symbol->label;
            __assume(label != 0);                   // invented: gives the symbol's pointer the original's register
            branch = Tuple::FindNextLabelOrInstrBB(label);
            tagPROBEINFO *other = branch->probe;
            if (other->branch.taken < probe->branch.taken) {
                if (other->branch.type == 3) {
                    Tuple *t = branch;
                    do {
                        other->branch.notTaken -= probe->branch.taken;
                        t = Tuple::FindNext(t, KIND_BRANCH);
                        other = t ? t->probe : 0;
                    } while (other->branch.type == 3);
                    if (other->branch.taken >= probe->branch.taken) {
                        other->branch.taken -= probe->branch.taken;
                        continue;
                    }
                }
                probe->branch.notTaken = other->branch.notTaken;
                probe->branch.taken = other->branch.taken;
                other->branch.taken = 0;
            } else {
                other->branch.taken -= probe->branch.taken;
            }
        } while (branch->label_30->symbol->label != target);
    } else {
        tagPROBEINFO *other = target->probe;
        if (State()->flakyCounts && other->branch.notTaken < probe->branch.taken)
            other->branch.notTaken = 0;
        else
            other->branch.notTaken -= probe->branch.taken;
    }
}

static __forceinline void CheckCount(__int64 &count)
{
    if (!tlsContext.flakyCounts && !PogoUsingSweepDataOrPGCSpaceOverflowed) {
        if (count < 0)
            tlsContext.badCounts = 1;
    } else if (count < 0) {
        count = 0;
    }
}

// The code before `t` runs `count` times more: up to the branch before it, which jumps so many times less.
// @ 0x1020dd20 exact
void PogoFgPushCountsUp(Tuple *t, __int64 count)
{
    for (; t; t = t->prev) {
        if (t->kind == KIND_BLOCK) {
            t->bb->count += count;
        } else if (t->kind == KIND_BRANCH && (t->condition_3c || IsConditionalOpcode(t)) && !(t->flags & TUPLE_FLAG_8)) {
            tagPROBEINFO *probe = t->probe;
            probe->branch.notTaken += count;
            CheckCount(probe->branch.notTaken);
            probe->branch.taken -= count;
            CheckCount(probe->branch.taken);
            return;
        } else if (t->kind == KIND_LABEL ||
                   (t->kind == KIND_BRANCH && !(t->condition_3c || IsConditionalOpcode(t)))) {
            return;
        }
    }
}

enum POGOCALLPROBETYPES { CALL_COUNT };
int PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
int PogoGetProfileCount(unsigned, __int64 *);
int PogoInsertCallProbe(Tuple *, Tuple *, POGOCALLPROBETYPES);

// The recursive call `call` at the end of `block` becomes a jump: its count leaves the function's entry count.
// @ 0x1020d030 forced 0,1,4,2,3,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28; reg _branch$1 edx; reg _next$1 ecx; reg t398 ecx; reg t399 edx; order 1 17 < 14; order 1 16 < 12
void PogoFgHandleTRE(tagBLOCK *block, Tuple *call, Tuple *)
{
    tagPROBEINFO *probe = call->probe;
    if (tlsContext.profileMode == 2) {
        __int64 calls, entries;
        tlsContext.callsite = probe->callsite;
        PogoGetCallInfoCount(probe, CALL_COUNT, &calls);
        ((ProbeCounters *&)tlsContext.callsite) = &(*(ProbeCounters *)tlsContext.ownSite);
        PogoGetProfileCount(0, &entries);
        *((ProbeCounters *)tlsContext.callsite)->values = entries - calls;
        PogoInsertCallProbe(call, call, CALL_COUNT);
        for (;;) {
            Tuple *next = call->next;
            if (next->kind != KIND_PRAGMA || next->opcode != OP_PROBE)
                break;
            Tuple::Remove(next, 0);
        }
    }
    Tuple *branch = Tuple::FindPrevInstr(block->last);
    if (IsConditional(branch) && branch->opcode == OP_JUMP_IF && !(branch->flags & TUPLE_FLAG_8))
        branch = Tuple::FindNextInstr(branch);
    if (IsConditional(branch) && branch->opcode != OP_JUMP_IF)
        branch->probe->branch.flags |= 0x40;
    call->probe = 0;
}
