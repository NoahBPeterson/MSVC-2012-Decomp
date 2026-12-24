// Common-tail merging, the driver (fgopt.obj): which pairs of jumps to one label FgDoCommonTailMerge is asked about,
// in which order, and the test that lets a merge skip the size rule.
#include "decls.h"

// Tuple kinds of 17.00 (one below 14.00's numbering).
enum {
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,
};

enum {
    OPCBRANCH = 0x54d,       // a conditional branch whatever its condition
    OPEPILOGSTART = 0x597,   // where the function's epilogue starts
};

// A reference to a label: one per branch that targets it, listed from the label tuple's src (+0x30).
struct BranchRef {
    void *field_0;
    BranchRef *next;         // 0x04
    char pad_8[0x8];
    Tuple *branch;           // 0x10: the branch that targets the label
    int field_14;
    unsigned mark;           // 0x18: FgTryCommonTailMerge's pass that last tried it; -1: not a candidate
};

#pragma pack(push, 1)
struct BranchTargetSym {     // the symbol of a branch's target operand (src +0x24)
    char pad_0[0x37];
    Tuple *label;            // 0x37: the label tuple
};
#pragma pack(pop)

// A conditional jump: a branch with condition setters, the generic conditional branch, or one of the machine's
// conditional jumps (the jmp forms inside that opcode range excluded).
#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPCBRANCH || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&   \
                           (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))
#define IS_GOTO(t) ((t)->kind == KIND_BRANCH && !IS_CBRANCH(t))
#define BR_TARGET(t) (((BranchTargetSym *)(t)->src->sym)->label)
#define REFS(label) ((BranchRef *)(label)->src)
// The merge credit FgDoCommonTailMerge keeps in a jump (+0x24).
#define CREDIT(t) ((t)->rangeNumber)

// The thread's compiler state; +0x10734 here is tls_1073c, the profile mode (1: the profile is being collected). The
// original reads it at +8 through this block, not through the variable's own address.
extern __declspec(thread) char tls_8[0x13000];

int __fastcall FgDoCommonTailMerge(tagFUNC *f, Tuple *j1, Tuple *j2, unsigned long pass, int *swappedOut);

// @ 0x10197990 forced 0,10,11,40,41,1,2,3,9,12,20,21,22,23,24,25,37,38,39,26,27,28,34,35,36,13/4,5,6,7,8~,14,15,16,17,18,19,29,30,31,32,33; recalc k0x54d off; prio k0x54d first; reg k0x54d ebx; reg k0x5bb edx; reg _t$1 esi; reg _p$1 edi
int __fastcall FgTailMergeWithoutCheck(Tuple *t, Tuple *p)
{
    if (IS_GOTO(t))
        return 1;
    if (t->kind == KIND_RETURN)
        return 1;
    if (t->kind == KIND_BRANCH && IS_CBRANCH(t) && !(t->flags & 8) && p->next && p->next->kind == KIND_LABEL &&
        BR_TARGET(t) == p->next) {
        int hops = 0;
        do {
            if (IS_GOTO(p)) {
                if (!Tuple::HasBranchLabel(p))
                    return 0;
                if (++hops > 7)
                    return 0;
                p = BR_TARGET(p);
            } else {
                if ((1 << p->kind) & ((1 << KIND_BRANCH) | (1 << KIND_SWITCH)))
                    return 0;
                if (p->opcode == OPEPILOGSTART)
                    return 1;
            }
            p = p->next;
        } while (p);
    }
    return 0;
}

// @ 0x100b4d10 forced 0,3,14,18,15,16,17,4,5,6,7,9,25,8,2,19,20,30~,37,32,10,11,12,21,22,23,24,13,26,27,28,29,1/31,33,34,35,36; shrinkwrap off; reg _a$2 ecx; speed off; counts entry=1000 bi@53.0=0:0:0 fill
int __fastcall FgTryCommonTailMerge(tagFUNC *f, Tuple *label)
{
    unsigned long pass;
    int merged;
    BranchRef *a;
    BranchRef *b;
    Tuple *base;
    int swapped;

    char *state = tls_8;
    __assume(state != 0);                 // keeps the original's `add eax, 8` (docs/codegen.md, Thread-local state)
    if (*(int *)&state[0x10734] == 1)
        return 0;
    for (a = REFS(label); a; a = a->next) {
        Tuple *j = a->branch;
        if (IS_GOTO(j)) {
            a->mark = 0;
            CREDIT(j) = 0;
        } else
            a->mark = (unsigned)-1;
    }
    merged = 0;
    pass = 0;
    for (;;) {
        bool again;                       // a merge moved the reference itself: look for a candidate afresh
        do {
            again = false;
            for (a = REFS(label);; a = a->next) {
                if (!a)
                    return merged;
                if (a->mark != (unsigned)-1)
                    break;
            }
            pass++;
            base = a->branch;
            bool more;                    // merged with one: go through the references after this one again
            do {
                more = false;
                for (b = a->next; b; b = b->next) {
                    if (b->mark < pass) {
                        if (FgDoCommonTailMerge(f, b->branch, base, pass, &swapped)) {
                            merged = 1;
                            if (REFS(label))
                                FgRemoveDeadRelocatedLabels();
                            if (swapped)
                                again = true;
                            else
                                more = true;
                            break;
                        }
                        b->mark = pass;
                    }
                }
            } while (more);
        } while (again);
        a->mark = (unsigned)-1;
    }
}
