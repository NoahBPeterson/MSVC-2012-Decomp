// Loop rotation: the zero-trip test.
#include <intrin.h>

struct tagFUNC;
struct tagBLOCK;
struct tagARC;
struct tagSYMBOL;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagPOGOCALLSITE;
struct tagPROBEINFO;
struct tagPOGOBRANCHINFO;
enum POGOBRANCHTYPE { POGO_BRANCH_COND = 1 };
enum POGOBRANCHSTATUS { POGO_STATUS_NONE };

struct tagPROBEINFO {
    tagPOGOCALLSITE *site;          // 00
    char field_4[4];
    unsigned id;                    // 08
    char field_c[4];
    unsigned count;                 // 10
};

struct tagPOGOBRANCHINFO {
    char field_0[0x14];
    int field_14;                   // 14
};

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 04
    unsigned opcode;                // 08
    unsigned char kind;             // 0c
    unsigned char flags;            // 0d
    char field_e[0x18 - 0xe];
    Tuple *prev;                    // 18
    char field_1c[0x24 - 0x1c];
    void *sym;                      // 24: an operand's symbol
    void *block;                    // 28: a label's block; a branch's probe
    char field_2c[4];
    Tuple *src;                     // 30
    char field_34[0x3c - 0x34];
    int field_3c;                   // 3c

    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
    static void __fastcall InsertBefore(Tuple *at, Tuple *t);
    static void __fastcall InsertAfter(Tuple *at, Tuple *t);
    static void __fastcall InsertListAfter(Tuple *at, Tuple *list, Tuple *end);
    static void __fastcall Remove(Tuple *t, int keep);
    static Tuple *__fastcall FindNextInstr(Tuple *t);
    static Tuple *__fastcall CopyUniqueList(Tuple *list, Tuple **last);
    static void __fastcall ReplaceBranchTarget(Tuple *branch, Tuple *label, int keep);
    static void __fastcall InvertCBranch(Tuple *branch);
    void set_wasZeroTripTested(unsigned char on);
};

#pragma pack(push, 1)
struct LABELSYM {
    char field_0[0x37];
    Tuple *label;                   // 37
};
#pragma pack(pop)

// The symbol of a branch's flags operand: the tuple that set them.
struct FLAGSYM {
    char field_0[0x18];
    Tuple *def;                     // 18
};

struct tagLOOP;

struct tagBLOCK {
    tagBLOCK *next;                 // 00
    tagBLOCK *prev;                 // 04
    tagARC *preds;                  // 08
    tagARC *succs;                  // 0c
    char field_10[0x1c - 0x10];
    Tuple *first;                   // 1c
    Tuple *last;                    // 20
    char field_24[0xac - 0x24];
    tagLOOP *loop;                  // ac
};

struct tagARC {
    tagARC *nextSucc;               // 00
    tagARC *nextPred;               // 04
    tagBLOCK *src;                  // 08
    tagBLOCK *dst;                  // 0c
};

struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                // 08
    char field_c[0x14 - 0xc];
    tagBLOCK *head;                 // 14
    tagBLOCK *tail;                 // 18
    char field_1c[0x4c - 0x1c];
    unsigned flags;                 // 4c: 1 irreducible, 2 rotated
};

struct tagFUNC {
    char field_0[0xc];
    tagLOOP *loops;                 // 0c
};

enum {
    TK_BRANCH = 0x11,
    TK_PROBE = 0x14,
    TK_LABEL = 0x1a,
    OP_DONTROTATE = 0x583,
    OP_ZTRIPPROBE = 0x58f,
};

tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
int __fastcall LgHasZtripTest(tagLOOP *loop, tagBLOCK *head);
int __fastcall LgUsefulZtripTest(tagFUNC *func, tagLOOP *loop, tagBLOCK *head, tagBLOCK *tail);
int __fastcall LgDontDupLoopTest(tagBLOCK *head);
int __fastcall LgIsLoopBody(tagLOOP *loop, tagBLOCK *b);
int __fastcall LgTransferDest(tagARC *a, Tuple *label, Tuple *oldLabel, tagFUNC *func);
void __fastcall LgUpdateTails(tagLOOP *loop, tagBLOCK *tail);
void __fastcall FgChangeSource(tagARC *a, tagBLOCK *src, tagFUNC *func);
void __fastcall FgChangeSink(tagARC *a, tagBLOCK *dst, tagFUNC *func);
Tuple *__fastcall FgMakeGoto(Tuple *label, Tuple *at);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *func, tagBLOCK *b, Tuple *at);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);
tagSYMBOL *__fastcall newlabel();
void __fastcall ItfChangeToRealIndex(Tuple *t);
int __fastcall PogoPreProbeZeroTripTest(tagBLOCK *head);
void __fastcall PogoProbeZeroTripTest(tagFUNC *func, Tuple *branch, Tuple *copy);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfoFromData(tagPOGOCALLSITE *site, unsigned id, unsigned count,
                                                           POGOBRANCHTYPE type);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfo(tagPROBEINFO *probe);
POGOBRANCHSTATUS __fastcall PogoGetBranchStatus(tagPROBEINFO *probe);
int __fastcall PogoBranchStatusIsLive(POGOBRANCHSTATUS status);

extern __declspec(thread) int tls_dcf4;     // whether loops are to be rotated
extern __declspec(thread) int tls_1073c;    // the profile mode: 1 instrument, 2 optimise with a profile

// The original compares the variable in memory at each test; the __assume keeps the two reads apart.
static __forceinline int ProfileMode()
{
    int mode = tls_1073c;
    __assume(mode >= 0);
    return mode;
}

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

// The original finishes each of these loads before it computes the next address; the __assume keeps that order.
static __forceinline Tuple *NextOf(Tuple *t)
{
    Tuple *next = t->next;
    __assume(next != 0);
    return next;
}

static __forceinline Tuple *BranchLabel(Tuple *branch)
{
    return ((LABELSYM *)branch->src->sym)->label;
}

// The loop's head ends in a conditional exit and its tail in a jump back to the head: copy the head's test below
// the tail (inverted, back to the head) and leave the original above the loop as the zero-trip guard. With
// instrumentation (profile flag 1) the test is only probed; with a profile (2) a branch whose recorded status is
// live keeps its place.
// @ 0x100496c0 open 94% regalloc: with frame align pad, speed off, counts entry=1000 L8#1=1/0 L32#1=1/0 L51#1=1/0 L56#1=1/0 L153#1=1/0 L137#3=1/0 fill, conv Remove dead=1, conv LgHasZtripTest dead=1 and reg head edi, back and lower edx, the cold area is nearly the original's and about 55 instructions differ. Left: ours spills func (ebx throughout in the original) and has two stack slots more; the original keeps 0x54d in esi for the opcode tests (ours 0x627), end in edi over the old test's loop, and loop in eax and ecx after the copy (ours edi)
int __fastcall LgZtripTest1(tagLOOP *loop, tagFUNC *func)
{
    if (!loop)
        return 0;
    if (tls_dcf4 == 0)
        return 0;
    tagBLOCK *head = loop->head;
    if (loop->flags & 1) {
        if (tls_1073c == 2) {
            Tuple *jcc = head->last->prev;
            if (jcc->kind == TK_BRANCH && !IsUncondBranch(jcc) && jcc->opcode != 0x54d)
                PogoProbeZeroTripTest(func, jcc, 0);
        }
        return 0;
    }
    if (head) {
        for (Tuple *t = NextOf(head->first); t != head->last; t = t->next)
            if ((t->flags & 1) && t->opcode == OP_DONTROTATE)
                return 0;
    }
    tagBLOCK *pre = head->prev;
    tagBLOCK *tail = loop->tail;
    Tuple *u = pre->first;
    do
        u = u->next;
    while (u != pre->last);
    Tuple *back = tail->last->prev;
    if (back->kind != TK_BRANCH || !IsUncondBranch(back))
        return 0;
    if (!GrFindEdge((tagGRAPHNODE *)tail, (tagGRAPHNODE *)head))
        return 0;
    if (!LgHasZtripTest(loop, head)) {
        if (tls_1073c == 2) {
            Tuple *jcc = head->last->prev;
            if (jcc->kind == TK_BRANCH && !IsUncondBranch(jcc) && jcc->opcode != 0x54d)
                PogoProbeZeroTripTest(func, jcc, 0);
        }
        return 0;
    }
    if (!LgUsefulZtripTest(func, loop, head, tail))
        return 0;
    Tuple *jcc = head->last->prev;
    if (LgDontDupLoopTest(head))
        return 0;
    Tuple *exitLabel = BranchLabel(jcc);
    Tuple *cmp = ((FLAGSYM *)jcc->src->next->sym)->def;
    tagBLOCK *exitBlock = (tagBLOCK *)exitLabel->block;
    Tuple *between = 0;
    if (cmp->next != jcc && LgIsLoopBody(func->loops, exitBlock))
        return 0;
    back = tail->last->prev;
    if (ProfileMode() == 1) {
        PogoPreProbeZeroTripTest(head);
        PogoProbeZeroTripTest(func, jcc, 0);
        return 0;
    }
    if (ProfileMode() == 2) {
        Tuple *end = head->last;
        tagPROBEINFO *probe = (tagPROBEINFO *)end->prev->block;
        if (!PogoLookupBranchInfoFromData(probe->site, probe->id, 1, (POGOBRANCHTYPE)probe->count)) {
            tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(probe);
            if (info && info->field_14 == 0 && PogoBranchStatusIsLive(PogoGetBranchStatus(probe)))
                return 0;
        }
        for (Tuple *t = NextOf(head->first); t != end;) {
            Tuple *n = t->next;
            if (t->kind == TK_PROBE && t->opcode == OP_ZTRIPPROBE)
                Tuple::Remove(t, 0);
            t = n;
        }
    }
    if (cmp->next != jcc) {
        // code between the compare and the branch: it moves to the exit, which gets a block of its own
        between = cmp->next;
        jcc->prev->next = 0;
        cmp->next = jcc;
        jcc->prev = cmp;
        tagBLOCK *nb = FgSplitBlock(func, exitBlock->prev, exitBlock->first);
        nb->loop = nb->next->loop;
        Tuple *lab = Tuple::MakeLabel(newlabel());
        lab->block = nb;
        Tuple::InsertAfter(nb->first, lab);
        exitLabel = lab;
        Tuple::ReplaceBranchTarget(jcc, lab, 0);
        tagARC *exitArc = (tagARC *)GrFindEdge((tagGRAPHNODE *)head, (tagGRAPHNODE *)nb->next);
        FgChangeSink(exitArc, nb, func);
        FgAddArc(func, nb, nb->next);
    }
    // the head's test moves to the end of the block before the loop
    jcc->next = 0;
    Tuple::InsertListAfter(pre->last->prev, NextOf(NextOf(head->first)), 0);
    head->first->next->next = head->last;
    head->last->prev = NextOf(head->first);
    for (tagARC *a = head->succs; a;) {
        tagARC *n = a->nextSucc;
        if (a->dst != head->next)
            FgChangeSource(a, pre, func);
        a = n;
    }
    // a label for the copy, just before the tail's jump back
    Tuple *lab;
    Tuple *top = tail->first;
    unsigned char kind = top->next->kind;
    _ReadWriteBarrier();    // both barriers: the original reads top->next again each time
    if (kind == TK_LABEL && back->prev == top->next) {
        _ReadWriteBarrier();
        lab = top->next;
    }
    else {
        lab = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(back, lab);
        lab->block = tail;
    }
    if (lab != NextOf(tail->first)) {
        tagBLOCK *lower = FgSplitBlock(func, tail, lab);
        lower->loop = tail->loop;
        for (tagARC *a = tail->succs; a;) {
            tagARC *following = a->nextSucc;
            FgChangeSource(a, lower, func);
            a = following;
        }
        FgAddArc(func, tail, lower);
        tail = lower;
    }
    Tuple::Remove(back, 0);
    jcc->next = 0;
    Tuple *copy = Tuple::CopyUniqueList(Tuple::FindNextInstr(NextOf(pre->first)), 0);
    jcc->next = pre->last;
    Tuple::InsertListAfter(lab, copy, 0);
    Tuple *jcc2 = tail->last->prev;
    for (Tuple *t = NextOf(tail->first); t != tail->last; t = t->next)
        ItfChangeToRealIndex(t);
    Tuple::ReplaceBranchTarget(jcc2, NextOf(head->first), 0);
    Tuple::InvertCBranch(jcc2);
    jcc2->set_wasZeroTripTested(1);
    for (tagARC *a = head->preds; a;) {
        tagARC *n = a->nextPred;
        if (a->src != tail && a->src != head->prev && !LgTransferDest(a, lab, NextOf(head->first), func))
            FgChangeSink(a, tail, func);
        a = n;
    }
    LgUpdateTails(loop, tail);
    tagBLOCK *exit = FgSplitBlock(func, tail, FgMakeGoto(BranchLabel(jcc), tail->last));
    exit->loop = loop->parent;
    if (loop->parent && loop->parent->tail == tail)
        LgUpdateTails(loop->parent, exit);
    FgAddArc(func, tail, exit);
    FgAddArc(func, exit, (tagBLOCK *)BranchLabel(jcc)->prev->block);
    if (between) {
        Tuple *betweenCopy = Tuple::CopyUniqueList(between, 0);
        Tuple::InsertListAfter(exitLabel, betweenCopy, 0);
        Tuple::InsertListAfter(NextOf(head->first), between, 0);
    }
    if (tls_1073c != 0)
        PogoProbeZeroTripTest(func, jcc, jcc2);
    loop->flags |= 2;
    return 1;
}
