// build: ltcg /Ob1
// Turning a loop's back edge around. The callers rely on the registers that LurBlockOutside leaves alone, so the
// functions are compiled together.
#include "tuple.h"
#include "lur.h"

struct tagFUNC {
    int field_0;
    int field_4;
    struct tagGRAPH *graph;                        // 0x8
};
struct tagARC;
struct tagGRAPHEDGE;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                                  // 0x37: a code label's tuple
};
#pragma pack(pop)

// The thread's data, reached through a pointer to its offset 8.
struct LurThread {
    char field_0[0xefb4];
    Tuple *backBranch;                             // 0xefb4
    Tuple *exitLabel;                              // 0xefb8
};
// Defined, not declared, so that the one-file link gives the fields the offsets they have in the original.
__declspec(thread) struct ThreadState {
    char field_0[8];
    LurThread lur;
} tls_0;

static __forceinline void Unlink(Tuple *t)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
}

Tuple *__fastcall LurExitLabel(tagBLOCK *block);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);

// @ 0x101d1f60 exact
tagBLOCK *__fastcall LurBlockOutside(tagLOOP *loop, tagBLOCK *block)
{
    BlockNest *n;
    for (n = block->nests; n; n = n->next) {
        BlockNest *inner = n->nested;
        if (inner->owner != loop)
            return (tagBLOCK *)inner;
    }
    return 0;
}

// @ 0x101d2d50 forced reg t262 ecx; reg t264 ecx
void __fastcall LurInvertBackEdge(tagLOOP *loop, tagFUNC *func, Tuple *target, Tuple *branch, tagBLOCK *outside)
{
    Tuple *label = LurExitLabel(outside);
    LurThread *state = &tls_0.lur;
    __assume(state != 0);
    state->exitLabel = label;
    if (branch->opcode == 0x547) {
        Tuple::RemoveFromBranchList(target, branch);
        Unlink(branch);
        BlockNest *back = 0;
        for (BlockNest *e = loop->latch->nests; e; e = e->next) {
            if ((tagBLOCK *)e->nested == loop->header)
                back = e;
        }
        GrDeleteEdge(func->graph, (tagGRAPHEDGE *)back);
        FgAddArc(func, loop->latch, outside);
    } else {
        BlockNest *back;
        BlockNest *exit;
        Tuple::InvertCBranch(branch);
        Tuple::RemoveFromBranchList(target, branch);
        branch->src->field_24 = label->field_2c;
        Tuple::AddToBranchList(label, branch);
        for (BlockNest *e = loop->latch->nests; e; e = e->next) {
            if ((tagBLOCK *)e->nested == loop->header)
                back = e;
            else
                exit = e;
        }
        GrDeleteEdge(func->graph, (tagGRAPHEDGE *)back);
        FgAddArc(func, loop->latch, (tagBLOCK *)exit->nested);
    }
}

// @ 0x101d3980 forced frame align pad
Tuple *__fastcall LurUndoBackEdge(tagLOOP *loop, tagFUNC *func, tagBLOCK **result, int *branchesOnNotEqual)
{
    Tuple *branch = loop->latch->field_20->prev;
    LurThread *state = &tls_0.lur;
    __assume(state != 0);
    state->backBranch = branch;
    Tuple *target = ((tagSYMBOL *)branch->src->field_24)->label;
    tagBLOCK **__restrict outside = result;
    *outside = 0;
    for (LurExit *e = loop->exits; e; e = e->next) {
        tagBLOCK *block = LurBlockOutside(loop, e->block);
        if (!*outside)
            *outside = block;
        else if (block != *outside)
            return 0;
    }
    LurInvertBackEdge(loop, func, target, branch, *outside);
    *branchesOnNotEqual = branch->opcode == 0x546;
    return target;
}
