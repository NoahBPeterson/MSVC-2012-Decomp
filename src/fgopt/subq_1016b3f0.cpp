// FgEarlyTailDup (fgopt.obj): copy a tiny return block into every predecessor (speed only).
// The blocks and arcs are the compiler's flow graph; offsets as in probe_info.h.
// build: ltcg
#include "tuple.h"

struct tagSYM;
struct tagARC;
struct tagBLOCK;

struct tagARC {
    tagARC *nextSucc;               // 0x00
    tagARC *nextPred;               // 0x04
    tagBLOCK *source;               // 0x08
    tagBLOCK *sink;                 // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *preds;                  // 0x08
    tagARC *succs;                  // 0x0c
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

struct tagFUNC {
    tagSYM *symbol;                 // 0x00
    int field_4;                    // 0x04
    tagFLOWGRAPH *graph;            // 0x08
};

// A reference to a label, listed from the label tuple's src.
struct BranchRef {
    void *field_0;
    BranchRef *next;                // 0x04
    char pad_8[8];
    Tuple *branch;                  // 0x10
};

// The compiler's thread-local state, from the first offset that the link of this file gives it.
struct ThreadState {
    char field_50[0xdd08 - 0x50];
    int speed;                      // 0xdd08
    char field_dd0c[0x1073c - 0xdd0c];
    int pogoFlag;                   // 0x1073c
};
extern __declspec(thread) ThreadState tls_50;

enum {
    KIND_CALL = 0x0e,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,
    KIND_PRAGMA = 0x14,
    KIND_TUPLIST = 0x15,
    OPCBRANCH = 0x54d,           // a branch whatever its condition
    OPASM = 0x555,
    OPSIDEEFFECT = 0x577,
    OPPROBE = 0x58f,
    KMASK_BRANCH_SWITCH = 0xa0000
};

#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPCBRANCH || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&   \
                           (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))

void __fastcall FgMergeBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall FgInsertSafeAirlockBlock2(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The mask kept in a variable: the original does the `and` of a kind test, not a `test`.
static __forceinline int EndsInJump(Tuple *t)
{
    int mask = (1 << KindOf(t)) & KMASK_BRANCH_SWITCH;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int Speed()
{
    int speed = tls_50.speed;
    __assume(&tls_50 != 0);
    return speed;
}

// The two searches leave edx alone, which FgEarlyTailDup relies on.
__declspec(noinline) Tuple *Tuple::FindPrevLabelOrInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
        if (t->kind == KIND_LABEL)
            return t;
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

// @ 0x1016b3f0 forced 0,4,5,6,7,12,13,14,15,16,17,21,22,30,33,19,28,20,2,1,3,18,31,32,24,25,43,44,46,47,26,34,35,36,51,52,53,37,50,38,39,40,41,58,59,42,54,55,60,61,74,75,76,83,66,67,68,69,89,62,63,73,56,57,70,92,65,45,71,72,64,8/10,11,9~,27~,23,29,48,49,77,78,79,80,81,82,90,91~,84,85,86,87,88~; conv ?FgInsertSafeAirlockBlock2@@YIPAUtagBLOCK@@PAUtagFUNC@@PAUtagARC@@PAU1@2PAPAU1@@Z dead=4; counts entry=100000 bi@17.0=0:0:0 bi@49.0=0:0:0 bi@53.0=0:0:0 bi@117.0=0:0:0 fill; speed off; recalc _speed$1 on; reg _exit$1 edx; reg _retb$1#1 edx; reg _retb$1#2 edx
void __fastcall FgEarlyTailDup(tagFUNC *f)
{
    if (Speed() == 0)
        return;
    tagBLOCK *retb = f->graph->last;
    Tuple *lab = Tuple::FindPrevLabelOrInstrBB(retb->last);
    if (lab != 0) {
        for (BranchRef *r = (BranchRef *)lab->src; r != 0; r = r->next)
            if (r->branch->opcode != OPCBRANCH)
                return;
    }
    retb = retb->prev;
    Tuple *t = Tuple::FindNextLabelOrInstrBB(retb->first);
    if (t == 0)
        return;
    if (t->kind != KIND_LABEL)
        return;
    if (EndsInJump(Tuple::FindPrevLabelOrInstrBB(retb->last)))
        return;
    while (t->kind == KIND_LABEL)
        t = t->next;
    int n = 0;                      // instructions in the code to copy
    for (Tuple *scan = t; scan->kind != KIND_BLOCK; scan = scan->next) {
        if (scan->kind == KIND_CALL
            || (scan->kind == KIND_TUPLIST && scan->opcode == OPASM)
            || (tls_50.pogoFlag != 0 && scan->kind == KIND_PRAGMA && scan->opcode == OPPROBE))
            return;
        if ((scan->flags & TUPLE_IS_INSTR) && scan->opcode != OPSIDEEFFECT)
            n++;
    }
    if (n == 0)
        return;
    if (n > (Speed() != 0) + 1)
        return;
    // empty predecessor blocks are merged away first
    tagARC *next;
    for (tagARC *arc = retb->preds; arc != 0; arc = next) {
        next = arc->nextPred;
        if (arc->source->first->next == arc->source->last)
            FgMergeBlock(f, arc->source, retb);
    }
    int npreds = 0;
    for (tagARC *pred = retb->preds; pred != 0; pred = pred->nextPred) {
        tagBLOCK *from = pred->source;
        Tuple *jump = Tuple::FindPrevLabelOrInstrBB(from->last);
        if (jump != 0 && ((jump->flags & 8) || KindOf(jump) == KIND_SWITCH))
            return;
        from->flags &= ~1u;
        npreds++;
    }
    int limit = Speed() ? 2 : 1;
    if (npreds * n > limit * 4)
        return;
    // cut the code [t .. before the block's last tuple] out as a list
    Tuple *lastT = retb->last->prev;
    t->prev->next = lastT;
    lastT->prev->next = 0;
    lastT->prev = t->prev;
    t->prev = 0;
    for (;;) {
        Tuple *at;
        tagARC *open = retb->preds;
        while (open != 0 && (open->source->flags & 1))
            open = open->nextPred;
        if (open == 0)
            return;
        tagBLOCK *block = open->source;
        Tuple *exit = Tuple::FindPrevLabelOrInstrBB(block->last);
        if (block == retb->prev) {
            if (exit != 0 && exit->kind == KIND_BRANCH && IS_CBRANCH(exit))
                block = FgInsertAirlockBlock(f, open, block, retb);
            at = block->last->prev;
        } else if (exit->kind == KIND_BRANCH && !IS_CBRANCH(exit)) {
            at = exit->prev;
        } else {
            block = FgInsertSafeAirlockBlock2(f, open, block, retb, 0);
            at = block->first->next;
            if (at->kind != KIND_LABEL)
                at = at->prev;
        }
        Tuple::InsertListAfter(at, --npreds ? Tuple::CopyUniqueList(t, 0) : t, 0);
        block->flags |= 1;
    }
}
