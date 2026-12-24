// build: ltcg
// fgopt.obj: loop inversion.
// The compiler-internal records are known only from the code that reads them, so their member names are inferred;
// the public function names and their mangled types are exactly those of c2.dll 17.00.61030.
#include "tuple.h"

struct tagFUNC;
struct tagFGDAGGRAPH;
struct tagDAGNODE;
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct tagBLOCK;

// A node of the fg DAG (offsets read off the code here and of FgDagUseTailNode/FgDagRemoveFromReadyList).
struct tagDAGNODE {
    char pad_0[4];
    tagDAGNODE *field_4;        // 0x04
    char pad_8[8];
    tagDAGNODE *next;          // 0x10
    tagDAGNODE *prev;          // 0x14
    Tuple *link18;             // 0x18
    Tuple *atom;               // 0x1c
};

struct tagFGDAGGRAPH {
    char pad_0[4];
    tagDAGNODE *field_4;       // 0x04
    tagDAGNODE *ready;         // 0x08
    tagDAGNODE *readyTail;     // 0x0c
    char pad_10[0x28];
    Tuple *field_38;           // 0x38
    unsigned char field_3c;    // 0x3c
};

struct tagFUNC {
    tagSYMBOL *symbol;         // 0x00
    int field_4;               // 0x04
    tagFLOWGRAPH *graph;       // 0x08
    char pad_c[0x48 - 0xc];
    int field_48;              // 0x48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;            // 0xe4
};

// The tuple a symbol points at from +0x37 (packed: it sits unaligned).
#pragma pack(push, 1)
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;     // 0x08
    char pad_9[3];
    struct SymInfo *field_c;   // 0x0c
    char pad_10[8];
    Tuple *field_18;           // 0x18
    char pad_1c[0x37 - 0x1c];
    Tuple *field_37;           // 0x37
};
#pragma pack(pop)

struct SymInfo {
    char pad_0[0x10];
    int field_10;              // 0x10
};

// A record of the branch list hung off that tuple: next at +4, the branch tuple at +0x10.
struct BranchRecord {
    char pad_0[4];
    BranchRecord *next;        // 0x04
    char pad_8[8];
    Tuple *branch;             // 0x10
};

struct LabelTuple {
    char pad_0[0x30];
    BranchRecord *records;     // 0x30
};

// The thread's block. One variable, so that the link keeps the offsets.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct FgThread {
    char field_0[0xdcb0];
    int sourceLine;                                 // 0xdcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                                       // 0xdcbc
    char field_dcc0[0xdd08 - 0xdcc0];
    int field_dd08;                                 // 0xdd08
    char field_dd0c[0x1073c - 0xdd0c];
    int profileMode;                                // 0x1073c, 2: the function has profile counts
};
__declspec(thread) FgThread tls_0;

Tuple *__fastcall FgIsInvBranch(Tuple *a, Tuple *b);
Tuple *__fastcall FgDagFindStartTuple(Tuple *t, Tuple *limit);
void __fastcall FgDagInitializeGraphHelper(tagFGDAGGRAPH *g, int init);
void __fastcall DagBuildGraph(tagFGDAGGRAPH *g, Tuple *first, Tuple *last);
void __fastcall FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *g);
void __fastcall FgDagUseTailNode(tagFGDAGGRAPH *g, tagDAGNODE *n);
void __fastcall FgDagUseHeadNode(tagFGDAGGRAPH *g, tagDAGNODE *n);
void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *g, tagDAGNODE *n);
int __fastcall FgDagMoveUserLabels(Tuple *t, Tuple *where, Tuple **out);
unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);
void __fastcall PogoFgFixMerge(Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e);
void __fastcall PogoFgFixLoopInversion(Tuple *a, Tuple *b);
void __fastcall FgRelocateLabelsForMerge(Tuple *a, Tuple *b, Tuple *c, Tuple *d, unsigned long e, int f);
void __fastcall FgRemoveDeadRelocatedLabels();
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeGoto(Tuple *a, Tuple *b);

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
// A branch that can be inverted (0x54d is the goto).
static __forceinline bool IsCondBranch(Tuple *t)
{
    if (t->kind != 0x11 || t->field_3c)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}

// The body stands here because the link knows that it leaves both of its arguments alone.
__declspec(noinline) void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    if (graph->ready == node)
        graph->ready = node->next;
    else
        node->prev->next = node->next;
    if (graph->readyTail == node)
        graph->readyTail = node->prev;
    else
        node->next->prev = node->prev;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short v = t->line;
    __assume(t != 0);
    return v;
}
// @ 0x100b48c0 open 98% regalloc: every call and store is there; the original also spills atom1/atom2 while they stay in ecx, and shares the reload of n1->atom after MoveBefore between the store and the argument
int __fastcall FgTryLoopInversion(tagFUNC *func, Tuple *t, tagFGDAGGRAPH *g1, tagFGDAGGRAPH *g2, int *flag)
{
    if (tls_0.profileMode == 1 || tls_0.field_dd08 != 0)
        return 0;

    Tuple *label = t->src->sym->field_37;
    Tuple *inv = FgIsInvBranch(label, t);
    Tuple *limit;                 // stays unset when no branch is found, as in the original
    if (inv) {
        limit = 0;
    } else {
        for (BranchRecord *r = ((LabelTuple *)label)->records; r; r = r->next) {
            if (IsCondBranch(r->branch)) {
                inv = FgIsInvBranch(r->branch, t);
                if (inv) {
                    limit = r->branch->next;
                    break;
                }
            }
        }
    }
    if (!inv)
        return 0;
    if (limit && limit != inv->next) {
        for (Tuple *p = inv->next; p != limit; p = p->next)
            if (p->kind != 0x11)
                return 0;
    }

    Tuple *start1 = FgDagFindStartTuple(t, inv);
    if (start1 == inv)
        return 0;
    Tuple *start2 = FgDagFindStartTuple(inv, label);
    if (start2 == label)
        return 0;

    FgDagInitializeGraphHelper(g1, *flag);
    DagBuildGraph(g1, start1, t->prev);
    FgDagRemoveUserLabelNodes(g1);
    FgDagUseTailNode(g1, g1->field_4);
    FgDagInitializeGraphHelper(g2, *flag);
    DagBuildGraph(g2, start2, inv->prev);
    FgDagRemoveUserLabelNodes(g2);
    FgDagUseTailNode(g2, g2->field_4);

    *flag = 0;
    int done = 0;
    int moved;
    do {
        moved = 0;
        for (tagDAGNODE *n1 = g1->ready; n1; n1 = n1->next) {
            Tuple *atom1 = n1->atom;
            if (atom1->kind == 0x1a) {
                Tuple *prev = atom1->prev;
                g1->field_3c |= 1;
                g1->field_38 = atom1;
                moved = 1;
                // The original reads the field back through the pointer it passes on: volatile.
                FgDagMoveUserLabels(prev, *(Tuple *volatile *)&g1->field_38, &g1->field_38);
                FgDagRemoveFromReadyList(g1, n1);
                FgDagUseTailNode(g1, n1);
                continue;
            }
            tagDAGNODE *n2;
            for (n2 = g2->ready; n2; n2 = n2->next) {
                Tuple *atom2 = n2->atom;
                if (atom2->kind == 0x1a) {
                    Tuple *prev = atom2->prev;
                    g2->field_3c |= 1;
                    g2->field_38 = atom2;
                    moved = 1;
                    FgDagMoveUserLabels(prev, *(Tuple *volatile *)&g2->field_38, &g2->field_38);
                    FgDagRemoveFromReadyList(g2, n2);
                    FgDagUseTailNode(g2, n2);
                } else if (FgMdInstrsMatch(n1->atom, atom2)) {
                    break;
                }
            }
            if (n2) {
                Tuple *prev = n1->atom->prev;
                Tuple::MoveBefore(g1->field_38 ? g1->field_38 : t, n1->atom);
                g1->field_38 = n1->atom;
                FgDagMoveUserLabels(prev, n1->atom, 0);
                FgDagRemoveFromReadyList(g1, n1);
                FgDagUseHeadNode(g1, n1);

                prev = n2->atom->prev;
                Tuple::MoveBefore(g2->field_38 ? g2->field_38 : inv, n2->atom);
                g2->field_38 = n2->atom;
                g2->field_3c |= FgDagMoveUserLabels(prev, n2->atom, 0) & 1;
                FgDagRemoveFromReadyList(g2, n2);
                FgDagUseHeadNode(g2, n2);

                done = 1;
                moved = 1;
            }
        }
    } while (moved);
    if (!done)
        return 0;

    Tuple *tail1 = g1->field_38->prev;
    Tuple *tail2 = g2->field_38->prev;
    if (tls_0.profileMode == 2) {
        PogoFgFixMerge(tail1->next, t, tail2, inv, 0);
        PogoFgFixLoopInversion(inv, t);
    }
    if (g1->field_3c & 1) {
        FgRelocateLabelsForMerge(tail1, t, tail2, inv, -1, 1);
        FgRemoveDeadRelocatedLabels();
    }
    Tuple::RemoveRange(tail1->next, t->next);

    tls_0.line = tail2->line;
    _ReadWriteBarrier();
    if (tail2->line)
        tls_0.sourceLine = tail2->line + func->field_48;
    Tuple *newLabel = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(tail2, newLabel);
    tls_0.line = tail1->line;
    _ReadWriteBarrier();
    if (tail1->line)
        tls_0.sourceLine = tail1->line + func->field_48;
    FgMakeGoto(newLabel, tail1->next);
    return 1;
}

