// build: ltcg
// Works out what each arc of a function needs: a counter, or nothing because its count follows from others.
// FgTakenNotTaken and LgIsParentLoop are here too, because the code relies on the registers they leave alone.
#include "probe_info.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

__declspec(noinline) void __fastcall FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *first = block->succs;
    tagARC *second = first->nextOut;
    *taken = first;
    tagBLOCK *sink = second->destination;
    *notTaken = second;
    if (sink != block->next) {
        *taken = second;
        *notTaken = first;
    }
}

__declspec(noinline) int __fastcall LgIsParentLoop(tagLOOP *loop, tagLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}

enum { OP_SWITCH_CALL = 0x103 };

// The label of the block that holds t.
static __forceinline Tuple *BlockTupleBefore(Tuple *t)
{
    Tuple *found = 0;
    for (t = t->prev; t; t = t->prev) {
        if (t->kind == KIND_BLOCK) {
            found = t;
            break;
        }
    }
    return found;
}

// Whether the probe that serves the late copies of a loop branch stands in the loop itself.
static __forceinline int ProbeInLoop(tagBLOCK *block, tagPROBEINFO *info)
{
    tagLOOP *loop = block->loop;
    if (!loop || block == loop->latch)
        return 0;
    Tuple *t = BlockTupleBefore(info->branch.probe);
    if (!t)
        return 1;
    tagLOOP *other = BlockOf(t)->loop;
    if (!other)
        return 1;
    return other != loop && LgIsParentLoop(loop, other);
}

// @ 0x10203050 forced reg s681 ecx; reg k1357 eax; prio _block$1 last; prio _types$1 last
void __fastcall PogoComputeArcProbeTypes(tagFUNC *func, POGOARCPROBE_ENUM *types)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *t = block->last->prev;
        unsigned char kind = t->kind;
        __assume(kind < 0x80);
        unsigned op;
        if (kind == KIND_VALUEOP || ((op = t->opcode) == OP_SWITCH_CALL && !Tuple::HasBranchLabel(t))) {
            for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
                types[arc->number] = PAP_IGNORED;
        } else if (kind == KIND_BRANCH && (t->field_3c || op == OP_BRANCH || (op > 0x5bb && !IsUnconditionalOp(op)))) {
            tagARC *taken, *notTaken;
            FgTakenNotTaken(block, &taken, &notTaken);
            tagPROBEINFO *info;
            if (op != OP_BRANCH)
                info = ProbeOf(t);
            _ReadWriteBarrier();        // keeps the second test of the opcode
            if (op == OP_BRANCH) {
                types[taken->number] = PAP_IGNORED;
                types[notTaken->number] = PAP_NONE;
            } else if (info->branch.type > PBT_LAST_REAL) {
                tagLOOP *target = taken->destination->loop;
                tagLOOP *loop = block->loop;
                if (loop && target != loop && !(target && LgIsParentLoop(target, loop)) && loop->exits && !loop->exits->next) {
                    // The branch leaves a loop with one exit.
                    tagARC *other = taken;
                    taken = notTaken;
                    notTaken = other;
                }
                if (info->branch.type == PBT_INTRINSIC) {
                    types[taken->number] = PAP_IGNORED;
                    types[notTaken->number] = PAP_NONE;
                } else {
                    if (info->branch.takenKnown)
                        types[taken->number] = PAP_IGNORED;
                    if (info->branch.notTakenKnown)
                        types[notTaken->number] = PAP_IGNORED;
                }
            } else {
                if (info->branch.isLoopBranch && !ProbeInLoop(block, info))
                    info->branch.isLoopBranch = 0;
                POGOARCPROBE_ENUM need;
                if (info->branch.isLoopBranch) {
                    tagPOGOBRANCHINFO *data = PogoLookupBranchInfo(info);
                    if (data)
                        data->hasLoopProbe = 1;
                    need = PAP_BRANCH;
                } else if (info->branch.takenProbed)
                    need = PAP_BRANCH;
                else if (info->branch.takenUnlikely)
                    need = PAP_UNLIKELY;
                else if (info->branch.takenKnown)
                    need = PAP_NONE;
                else
                    need = PAP_USUAL;
                types[taken->number] = need;
                if (info->branch.notTakenProbed)
                    need = PAP_BRANCH;
                else if (info->branch.notTakenUnlikely)
                    need = PAP_UNLIKELY;
                else if (info->branch.notTakenKnown)
                    need = PAP_NONE;
                else
                    need = PAP_USUAL;
                types[notTaken->number] = need;
            }
        }
        if (block->flags & 0x10)
            types[block->succs->number] = PAP_IGNORED;
    }
}
