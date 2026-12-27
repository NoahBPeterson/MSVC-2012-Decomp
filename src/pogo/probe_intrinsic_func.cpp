// Gives the branches and blocks of an expanded intrinsic their probe information.
#include "probe_info.h"

enum { OP_INTRINSIC_CALL = 0x51b };

// What a label's symbol says about it.
struct LabelBits {
    unsigned short bits_0 : 2;
    unsigned short fallThroughOnly : 1;                 // it is only reached by falling into it
    unsigned short bits_3 : 13;
};
static __forceinline int FallThroughOnly(Tuple *label)
{
    int only = ((LabelBits *)(label->field_2c + 0x47))->fallThroughOnly;
    if (!only)
        return 0;
    return only;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 0x80);
    return kind;
}

// Whether a kind is in a set of kinds, given as a mask.
static __forceinline int In(unsigned char kind, unsigned set)
{
    unsigned in = (1 << kind) & set;
    if (!in)
        return 0;
    return in;
}
static __forceinline int EndsExpansion(Tuple *t)
{
    return t->kind == KIND_LABEL || In(t->kind, 1 << KIND_BRANCH | 1 << KIND_VALUEOP) || t->kind == KIND_CALL
        || t->opcode == OP_INTRINSIC_CALL;
}

// How often a label is reached: the branches to the labels just before it, or `whole` when those reach back to `start`.
// t moves to the branch the walk ends at.
static __forceinline __int64 CountInto(Tuple *&t, Tuple *start, __int64 &whole)
{
    __int64 count = 0;
    do {
        if (t->kind == KIND_BRANCH)
            return count;
        if (t->kind == KIND_LABEL)
            count += PogoIntrinBranchFromCount(t, start, whole);
        t = t->prev;
    } while (t != start);
    return whole;
}

// The tuples of the expansion are those between `start` and the marker info->call.end.
// @ 0x10206380 forced frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; order 4 3 < 2; reg _block$1#1 ecx
void __fastcall PogoProbeIntrinsicFunc(Tuple *start, tagPROBEINFO *info, int)
{
    if (!start)
        return;
    State()->callsite = info->callsite;
    unsigned id = State()->profileMode == 1 ? 0 : info->id;
    Tuple *head = start->kind != KIND_BLOCK ? Tuple::FindPrev(start, KIND_BLOCK) : start;
    tagBLOCK *first = BlockOf(head);
    tagBLOCK *block = first;
    __int64 count;
    if (State()->profileMode == 2)
        count = first->count - PogoNonReturnCount(head, start);
    Tuple *t = start->next;
    Tuple *marker = info->call.end;
    Tuple *end = marker;
    while (!EndsExpansion(end) && end != t)
        end = end->prev;
    if (end->kind == KIND_CALL || (end->kind == KIND_BRANCH && IsRealBranch(end)))
        end = end->next;
    int site = 0;
    Tuple *next;
    for (; t != end; t = next) {
        next = t->next;
        if (t->kind == KIND_BRANCH) {
            State()->tls_107e0 = 1;
            block = FgSplitBlock(State()->func, block, next);
            if (KindOf(next) == KIND_LABEL)
                next->field_28 = 0;
            if (t->kind == KIND_BRANCH && IsRealBranch(t)) {
                tagPROBEINFO *probe = PogoSetBranchInfo(t, PBT_INTRINSIC, id);
                probe->branch.site = site++;
                if (State()->profileMode == 2) {
                    PogoSetBranchStatusDammit(probe, PBS_NONE);
                    if (site == 1 && info->call.flag_100) {
                        probe->branch.taken = count / 2;
                        count -= probe->branch.taken;
                    } else {
                        probe->branch.taken = 0;
                    }
                    probe->branch.hasCounts = 1;
                    probe->branch.notTaken = count;
                    tagBLOCK *target = BlockOf(TargetOf(t));
                    if (target)
                        PogoProbeIntrinsicLoop(target, block->prev, count, 0);
                }
            }
        } else if (t->kind == KIND_LABEL) {
            if (KindOf(t->prev) != KIND_BLOCK)
                block = FgSplitBlock(State()->func, block, t);
            *(tagBLOCK **)&t->field_28 = block;
            if (State()->profileMode == 2 && !FallThroughOnly(t)) {
                count = CountInto(t, start, first->count);
                if (t->kind == KIND_BRANCH && IsRealBranch(t))
                    count += ProbeOf(t)->branch.notTaken;
            }
        } else if (t->kind == KIND_CALL) {
            if (info->kind != PROBE_INFO_CALL || ProbeOf(t) == info)
                info = 0;
        } else if (t->opcode == OP_INTRINSIC_CALL) {
            if (ProbeOf(t))
                info = ProbeOf(t) == info ? 0 : info;
        }
    }
    Tuple::Remove(marker, 0);
}
