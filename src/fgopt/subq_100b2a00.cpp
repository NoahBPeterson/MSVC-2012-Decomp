// FgTryCommonHeadMerge: head-merge candidates (fgopt.obj) - the code before the label ends in a goto/return,
// so try each pair of plain gotos that target the label.
#include "decls.h"

// @ 0x100b2a00 forced 0,3,4,5,6,8,9,10,1,2,16,17,18,24,11,12,13,14,20,47,19,21,22,23,28,29,30,31,32,38,37,39,40,48,50,51,52,15,7/25,26,27,41,42,43,44,33,34,35,36,45,46~,49,53,54,55,56,57; shrinkwrap off; counts entry=100000 bi@53.0=0:0:0 bi@97.0=0:0:0 fill; speed off

enum {
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
};

// A reference to a label: one per branch that targets it, listed from the label tuple's src (+0x30).
struct BranchRef {
    void *field_0;
    BranchRef *next;         // 0x04
    char pad_8[0x8];
    Tuple *branch;           // 0x10
    int field_14;
    unsigned mark;           // 0x18
};

// A conditional jump: a branch with condition setters, the generic conditional branch, or one of the machine's
// conditional jumps (the jmp forms inside that opcode range excluded).
#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == 0x54d || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&          \
                       (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))
#define IS_GOTO(t) ((t)->kind == KIND_BRANCH && !IS_CBRANCH(t))
#define REFS(label) ((BranchRef *)(label)->src)

// The thread's compiler state; +0x10734 in its data is the profile mode (1: the profile is being collected).
// The data starts 8 bytes into the block, as the original's `add eax, 8` shows.
extern __declspec(thread) char tls_8[];

int __fastcall FgDoCommonHeadMerge(tagFUNC *f, Tuple *a, Tuple *b);

// The nearest instruction before t, or none.
static __forceinline Tuple *PrevInstr(Tuple *t)
{
    Tuple *p = t->prev;
    while (p) {
        if (p->flags & 1)
            return p;
        p = p->prev;
    }
    return 0;
}

int __fastcall FgTryCommonHeadMerge(tagFUNC *f, Tuple *label)
{
    char *state = tls_8;
    __assume(state != 0);                 // keeps the original's `add eax, 8`
    if (*(int *)&state[0x10734] == 1)
        return 0;
    Tuple *p = PrevInstr(label);
    if (!p)
        return 0;
    if (!(IS_GOTO(p) || p->kind == KIND_RETURN))
        return 0;
    for (BranchRef *r = REFS(label); r != 0; r = r->next) {
        Tuple *a = r->branch;
        if (!IS_GOTO(a) || (a->flags & 8))
            continue;
        for (BranchRef *r2 = r->next; r2 != 0; r2 = r2->next) {
            Tuple *b = r2->branch;
            if (!IS_GOTO(b) || (b->flags & 8))
                continue;
            if (FgDoCommonHeadMerge(f, a, b))
                return 1;
        }
    }
    return 0;
}
