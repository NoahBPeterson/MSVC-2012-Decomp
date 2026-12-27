// build: ltcg
// Inverting a conditional branch at the end of a block so that the jump behind it goes away.
#include "tuple.h"
#include "context.h"

#pragma pack(push, 1)
struct LABELSYM { char pad_0[0x37]; Tuple *target; };
#pragma pack(pop)
struct tagBLOCK;
struct tagARC {
    tagARC *nextSucc;           // 0
    char pad_4[0xc - 4];
    tagBLOCK *dest;             // c
    char pad_10[0x18 - 0x10];
    __int64 count;              // 18: how often the arc was taken
};
struct tagBLOCK {
    tagBLOCK *next;             // 0
    char pad_4[0xc - 4];
    tagARC *succs;              // c
    char pad_10[0x1c - 0x10];
    Tuple *first;               // 1c: the tuple that begins the block; its label comes next
    Tuple *last;                // 20
};
struct tagFUNC;

void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

// The walk from tuple/navigation.cpp: seeing it, the whole-program build knows that it leaves edx alone.
__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1)                       // an instruction
            return t;
        if (t->kind == 0x19)                    // the end of the block
            break;
    }
    return 0;
}

// The block ends in a branch over the next one, which only jumps: the branch gets the opposite condition and the
// jump's target, the jump gets the branch's, and the arcs follow. The result is the block the branch went to.
// @ 0x10048620 forced 0,1,2,6/3,4,5
tagBLOCK *__fastcall FgJumpInvert(tagBLOCK *block, tagFUNC *func)
{
    Tuple *branch = block->last->prev;
    tagBLOCK *jumpBlock = block->next;
    Tuple *jump = Tuple::FindNextInstrBB(jumpBlock->first);
    tagARC *taken = block->succs;
    if (taken->dest == jumpBlock)
        taken = taken->nextSucc;
    tagBLOCK *target = taken->dest;
    Tuple *label = target->first->next;
    Tuple::InvertCBranch(branch);
    Tuple::ReplaceBranchTarget(branch, ((LABELSYM *)jump->src->sym)->target, 0);
    Tuple::ReplaceBranchTarget(jump, label, 0);
    tagARC *jumpArc = jumpBlock->succs;
    FgChangeSink(taken, jumpArc->dest, func);
    FgChangeSink(jumpArc, target, func);
    if (tlsContext.profileMode == 2) {
        tagARC *other = block->succs;
        __int64 count = taken->count;
        if (other == taken)
            other = other->nextSucc;
        taken->count = other->count;
        other->count = count;
    }
    return target;
}
