// fgopt.obj branch-prediction and head-merging decisions.
#include "tuple.h"

struct tagBLOCK;
struct tagFUNC;
struct tagFLOWGRAPH;

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char pad_4[0x18];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char pad_24[0x94];
    int number;                 // 0xb8
};

struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;        // 0x08
};

#pragma pack(push, 1)
// What a symbol points at from +0x37, and the block at +0x28 of that.
struct SymAux {
    char pad_0[0x28];
    tagBLOCK *field_28;         // 0x28
};

struct tagSYM {
    char pad_0[0x37];
    SymAux *field_37;           // 0x37
};
#pragma pack(pop)

void __fastcall FgInvertAndSwapBranches(Tuple *a, Tuple *b);

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// A branch the profile can predict: the generic conditional branch or a machine jump.
static __forceinline bool ProfileBranch(Tuple *jump)
{
    unsigned op = jump->opcode;
    return op == 0x54d || (op > 0x5bb && !IsExtendedBranch(op));
}

static __forceinline tagBLOCK *BranchTarget(Tuple *t)
{
    return ((SymAux *)t->src->sym->field_37)->field_28;
}

static __forceinline void MaybeSwap(Tuple *a, Tuple *c, tagBLOCK *b)
{
    if (a->dst)
        return;
    tagBLOCK *ba = BranchTarget(a);
    tagBLOCK *bc = BranchTarget(c);
    int nb = b->number;
    if (bc->number <= nb && (ba->number > nb || ba->number < bc->number))
        FgInvertAndSwapBranches(a, c);
}

// @ 0x1018e9a0 forced 0,1,2,3,4,5,23,40,41,42,6,7,13,14,22,24,25,26,32,33,34,35,36,37,38,39/8,9,10,11,12,15,16,17,18,19,20,21,27,28,29,30,31
void __fastcall FgSimpleBranchPredict(tagFUNC *f)
{
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        Tuple *t = b->last->prev;
        if (t->kind == 0x11 && Tuple::HasBranchLabel(t) && !(t->flags & 8)) {
            Tuple *c;
            // Both arms set a flag that is tested once: the compiler then shares the jump after `flags & 8`.
            int found = 0;
            if (t->field_3c || ProfileBranch(t)) {
                c = b->next->first->next;
                if (c->kind == 0x11 && c->field_3c == 0 && !ProfileBranch(c) &&
                    Tuple::HasBranchLabel(c) && !(c->flags & 8))
                    found = 1;
            } else {
                c = t;
                t = t->prev;
                if (t->kind == 0x11 && (t->field_3c || ProfileBranch(t)) && !(t->flags & 8))
                    found = 1;
            }
            if (found)
                MaybeSwap(t, c, b);
        }
    }
}
