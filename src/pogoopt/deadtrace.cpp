// build: ltcg
// Deciding whether a dead trace goes to the cold section (pogoopt.obj). The whole-program build is what lets the
// calls to csize leave ecx as it is: csize reads only the tuple.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(flags)
CHECKED_READ(label)
CHECKED_READ(sym)

struct tagBLOCK;

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0: the entry block
    tagBLOCK *last;                 // 4: the exit block
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;            // 8
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0
    tagBLOCK *prev;                 // 4
    char pad_8[0x1c - 8];
    Tuple *first;                   // 1c: the block's start tuple
    Tuple *last;                    // 20: the start tuple of the next block
    char pad_24[0xd0 - 0x24];
    __int64 count;                  // d0: profile count
};

// A trace: blocks the layout keeps together.
struct TRACEBLOCK {
    TRACEBLOCK *next;
    tagBLOCK *block;
};

struct tagTRACE {
    tagTRACE *next;                 // 0
    TRACEBLOCK *blocks;             // 4
    TRACEBLOCK *last;               // 8
    char pad_c[0x18 - 0xc];
    unsigned flags;                 // 18: bit 0, a dead trace that stays in the function
};

// A reference to a label: the list hangs off the label tuple's `src`.
struct LABELREF {
    int field_0;
    LABELREF *next;                 // 4
    int field_8;
    int field_c;
    Tuple *branch;                  // 10: the branch or switch-table entry that refers to the label
};

// The symbol a branch's target operand names; its label tuple sits at the unaligned offset 0x37.
#pragma pack(push, 1)
struct LABELSYM {
    char pad_0[0x37];
    Tuple *label;                   // 37
};
#pragma pack(pop)

enum {
    TK_RETURN = 0x0f,
    TK_BRANCH = 0x11,
    TK_SWITCH = 0x13,
    TK_PRAGMA = 0x16,
    TK_BLOCK = 0x19,
    TK_LABEL = 0x1a,
    TK_CASE = 0x1d,                 // a switch-table entry; field_1c is its switch
};

// A jmp, as opposed to a jcc: the jcc opcodes are 0x5bc to 0x71c but for four.
static __forceinline int IsUncondBranch(Tuple *t)
{
    unsigned op;
    if (t->field_3c != 0)
        return 0;
    op = t->opcode;
    if (op == 0x54d)
        return 0;
    if (op <= 0x5bb)
        return 1;
    if (op >= 0x71d)
        return 1;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// The separation offset PogoOptInitSeparation gave a label, branch or switch (0: in the dead region).
static __forceinline unsigned short SepOffset(Tuple *t) { return t->rangeNumber; }

// Does the branch go to the label that starts the given block?
static __forceinline int BranchesToStart(Tuple *t, tagBLOCK *b)
{
    Tuple *start = b->first->next;
    return Read_label((LABELSYM *)Read_sym(t->src)) == start;
}
int __fastcall csize_body(Tuple *t);
unsigned __fastcall PogoOptInitSeparation(tagFUNC *func);
// The compiler's thread-local state; this file reads one flag of it, at 0x10760, through the state at offset 8. Defined
// here, so that this file's own link puts it at the start of the thread's block.
struct PogoTls {
    char pad_0[0x10760 - 8];
    int flakyCounts;                // 10760: the counts are not to be trusted (PogoFlakyCounts in the 2005 compiler)
};
struct ThreadState {
    char pad_0[8];
    PogoTls field_8;
};
__declspec(thread) ThreadState tls_0;

// A stand-in with csize's meaning, not its code: what matters is that it reads only the tuple.
__declspec(noinline) int __fastcall csize(tagFUNC *func, Tuple *t)
{
    return csize_body(t);
}

// A stand-in with HasBranchLabel's code (src/tuple/navigation.cpp): the whole-program build sees that it writes no
// memory, so the tuple's kind read before the call is still good after it.
__declspec(noinline) int Tuple::HasBranchLabel(Tuple *t)
{
    Tuple *src = t->src;
    int found = 0;
    if (src->kind == 4 && *((unsigned char *)src->sym + 0x34) == 3 && ((LABELSYM *)src->sym)->label)
        found = 1;
    return found;
}

// FindNextInstrBB's own code (src/tuple/navigation.cpp): the whole-program build sees that it leaves edx alone, which
// PogoOptSeparateDeadTraces relies on.
__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1)
            return t;
        if (t->kind == TK_BLOCK)
            break;
    }
    return 0;
}

// Should a dead trace go to the cold section? The score is the bytes the trace would cost there: its own code, plus
// a jump back to live code for each branch out of it (2 when the target is within 128 bytes of `deadStart`, else
// 5 for a jmp and 6 for a jcc; a jmp to a tail that ends in a return counts that tail), minus what the live
// branches into it save by staying short (3 for a jmp, 4 for a jcc, within 128 bytes; 4 for a case of a table
// switch), minus 5 when the live block before it falls into it. Separated when that is over 10 bytes, or when
// nothing live refers to it; a trace holding a switch is always separated.
// @ 0x10215e90 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,62,59,60,61,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93; reg _nextBlock$1 esi
__declspec(noinline) int __fastcall PogoOptShouldSeparateDeadTrace(tagFUNC *func, tagTRACE *trace, unsigned deadStart)
{
    int sawLiveRef = 0;
    int total = 0;
    for (TRACEBLOCK *n = trace->blocks; n; n = n->next) {
        tagBLOCK *b = n->block;
        tagBLOCK *nextBlock = n->next ? n->next->block : 0;
        Tuple *t = b->first->next;
        while (t != b->last) {
            unsigned char k = Read_kind(t);
            if (k == TK_LABEL) {
                for (LABELREF *r = (LABELREF *)t->src; r; r = r->next) {
                    Tuple *br = r->branch;
                    if (Read_kind(br) == TK_BRANCH) {
                        if (SepOffset(br)) {
                            int d = (int)(deadStart - SepOffset(br));
                            if (d < 0)
                                d = -d;
                            if (IsUncondBranch(br)) {
                                if (d < 0x80)
                                    total -= 3;
                            } else if (d < 0x80)
                                total -= 4;
                            sawLiveRef = 1;
                        }
                    } else if (Read_kind(br) == TK_CASE) {
                        Tuple *sw = (Tuple *)br->block;
                        if (SepOffset(sw)) {
                            if (sw->field_50 & 1)
                                total -= 4;
                            sawLiveRef = 1;
                        }
                    }
                }
            } else if (Read_flags(t) & 1) {
                if (k == TK_SWITCH)
                    return 1;
                if (k == TK_BRANCH && !(Read_flags(t) & 8) && Tuple::HasBranchLabel(t)) {
                    Tuple *target = Read_label((LABELSYM *)Read_sym(t->src));
                    int sz;
                    if (SepOffset(target)) {
                        int d = (int)(deadStart - SepOffset(target));
                        if (d < 0)
                            d = -d;
                        if (IsUncondBranch(t))
                            sz = d < 0x80 ? 2 : 5;
                        else
                            sz = d < 0x80 ? 2 : 6;
                        if (Read_kind(t) == TK_BRANCH && IsUncondBranch(t)) {
                            int run = 0;
                            Tuple *p = target;
                            for (;;) {
                                p = p->next;
                                if (Read_kind(p) == TK_BLOCK)
                                    break;
                                if (Read_kind(p) != TK_PRAGMA) {
                                    if (!(Read_flags(p) & 1))
                                        break;
                                    run += csize(func, p);
                                    if (Read_kind(p) == TK_RETURN)
                                        break;
                                }
                            }
                            if (Read_kind(p) == TK_RETURN)
                                sz = run;
                        }
                        total += sz;
                    } else if (!nextBlock || !BranchesToStart(t, nextBlock)) {
                        if (IsUncondBranch(t))
                            sz = 5;
                        else
                            sz = 6;
                        total += sz;
                    }
                } else
                    total += csize(func, t);
            }
            t = t->next;
        }
    }
    if (!sawLiveRef)
        return 1;
    tagBLOCK *first = trace->blocks->block;
    if (first->prev->count != 0) {
        Tuple *p = Tuple::FindPrevInstr(first->first);
        if (!(Read_flags(p) & 1) || Tuple::HasFallThrough(p))
            total -= 5;
    }
    return total > 10;
}

// Does the block do nothing but jump or return (or hold no instruction at all)?
static __forceinline int StartsWithJumpOrReturn(tagBLOCK *b)
{
    Tuple *u = Tuple::FindNextInstrBB(b->first);
    if (!u)
        return 1;
    if (u->kind == TK_BRANCH && IsUncondBranch(u))
        return 1;
    if (u->kind == TK_RETURN)
        return 1;
    return 0;
}

// Which dead traces go to the cold section. The function's exit block (and the block before it, when the exit starts
// with a label) counts as never run. A one-block trace that starts with a jmp or a return stays where it is; every
// other trace is asked PogoOptShouldSeparateDeadTrace. `*dead` becomes the traces that stay, in their order, then
// those that go, in theirs; the result is the first block of the first one that goes (0: none).
// @ 0x10215d00 forced reg sepHead edx; reg u#1 edx
tagBLOCK *__fastcall PogoOptSeparateDeadTraces(tagFUNC *func, tagTRACE **dead)
{
    if (!*dead)
        return 0;
    func->graph->last->count = 0;
    tagBLOCK *exit = func->graph->last;
    // the kind read once and tested twice: the original loads it into a register (`mov al, [eax+0xc] / cmp al, 0x1a`)
    unsigned char k = exit->first->prev->kind;
    if (k == TK_LABEL || k == TK_LABEL)
        exit->prev->count = 0;
    unsigned deadStart = PogoOptInitSeparation(func);
    PogoTls *state = &tls_0.field_8;
    __assume(state != 0);                                 // the address of a variable; keeps it in a register
    if (state->flakyCounts) {
        for (tagTRACE *t = *dead; t; t = t->next)
            for (TRACEBLOCK *n = t->blocks; n; n = n->next) {
                tagBLOCK *b = n->block;
                for (Tuple *u = b->first->next; u != b->last; u = u->next)
                    if (u->kind == TK_LABEL)
                        u->rangeNumber = 0;
            }
    }
    tagTRACE *sepTail = 0;
    tagTRACE *sepHead = 0;
    tagTRACE *stayTail = 0;
    tagTRACE *stayHead = 0;
    tagTRACE *t = *dead;
    while (t) {
        if ((t->blocks->next || !StartsWithJumpOrReturn(t->blocks->block)) &&
            PogoOptShouldSeparateDeadTrace(func, t, deadStart)) {
            if (sepTail)
                sepTail->next = t;
            else {
                sepHead = t;
                if (stayTail)
                    stayTail->next = t;
            }
            sepTail = t;
            t = t->next;
            sepTail->next = 0;
        } else {
            if (stayTail)
                stayTail->next = t;
            else
                stayHead = t;
            stayTail = t;
            t = t->next;
            stayTail->flags |= 1;
            stayTail->next = sepHead;
        }
    }
    *dead = stayHead ? stayHead : sepHead;
    return sepHead ? sepHead->blocks->block : 0;
}
