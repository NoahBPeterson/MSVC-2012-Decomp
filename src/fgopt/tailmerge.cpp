// build: ltcg
// FgTryTailMerge: the code before a branch and the code before its label end the same way: moves the equal instructions
// of both to the end of their blocks, lets the branch jump to the copy at the label and removes the one before it.
#include "tuple.h"

struct tagDAGNODE {
    char field_0[0x10];
    tagDAGNODE *next;     // 0x10
    tagDAGNODE *prev;     // 0x14
    char field_18[4];
    Tuple *tup;           // 0x1c
};
struct tagDAGGRAPH {
    tagDAGNODE *first;    // 0x00
    tagDAGNODE *last;     // 0x04
};
struct tagFGDAGGRAPH : tagDAGGRAPH {
    tagDAGNODE *head;     // 0x08: the nodes that are ready
    tagDAGNODE *tail;     // 0x0c
    char field_10[0x28];
    Tuple *anchor;        // 0x38: the first of the tuples moved to the end
    unsigned char moved;  // 0x3c: a user label was moved along
};
#pragma pack(push, 1)
struct BranchTargetSym {  // the symbol of a branch's target operand
    char field_0[0x37];
    Tuple *label;         // 0x37
};
#pragma pack(pop)

// The thread's block, defined whole: the link of this one file then gives its members their offsets in the original.
struct ThreadBlock {
    char field_0[0x1073c];
    int profileMode;      // 0x1073c: 1: the profile is being collected, 2: it is used
    char field_10740[0x3c];
    int field_1077c;
};
__declspec(thread) ThreadBlock tls_0;

enum { OP_577 = 0x577 };   // never merged, even when both sides have it

Tuple *__fastcall FgDagFindStartTuple(Tuple *t, Tuple *limit);
void __fastcall FgDagInitializeGraphHelper(tagFGDAGGRAPH *, int);
void __fastcall DagBuildGraph(tagDAGGRAPH *, Tuple *, Tuple *);
void __fastcall FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *);
void __fastcall FgDagUseTailNode(tagFGDAGGRAPH *, tagDAGNODE *);
unsigned char __fastcall FgMdInstrsMatch(Tuple *, Tuple *);
int __fastcall FgDagMoveUserLabels(Tuple *, Tuple *, Tuple **);
void __fastcall FgMergeInterferenceInfo(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);
void __fastcall FgRelocateLabelsForMerge(Tuple *, Tuple *, Tuple *, Tuple *, unsigned long, int);
void __fastcall FgRemoveDeadRelocatedLabels();
void __fastcall PogoFgFixMerge(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);
int __fastcall PogoOptExtendCodesegAfterTuple(Tuple *);

// The body of readylist.cpp: the link sees which registers it leaves alone.
__declspec(noinline) void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    if (graph->head == node)
        graph->head = node->next;
    else
        node->prev->next = node->next;
    if (graph->tail == node)
        graph->tail = node->prev;
    else
        node->next->prev = node->prev;
}

// @ 0x100b6d60 forced 0,2,3,4,5,6,7,11,12,16,18,19,20,26,27,28,29,1,38,17,21,22,23,24,25,30,32,34,37,8,10,13,15,33,9,14/31,35,36; frame align pad
int __fastcall FgTryTailMerge(Tuple *branch, tagFGDAGGRAPH *ga, tagFGDAGGRAPH *gb, int *init)
{
    if (tls_0.profileMode == 1)
        return 0;
    Tuple *label = ((BranchTargetSym *)branch->src->sym)->label;
    Tuple *startA = FgDagFindStartTuple(branch, label);
    if (startA == branch)
        return 0;
    Tuple *startB = FgDagFindStartTuple(label, branch);
    if (startB == label)
        return 0;
    FgDagInitializeGraphHelper(ga, *init);
    DagBuildGraph(ga, startA, branch->prev);
    FgDagRemoveUserLabelNodes(ga);
    FgDagUseTailNode(ga, ga->last);
    FgDagInitializeGraphHelper(gb, *init);
    DagBuildGraph(gb, startB, label->prev);
    FgDagRemoveUserLabelNodes(gb);
    FgDagUseTailNode(gb, gb->last);
    *init = 0;

    int merged = 0;
    int progress;
    do {
        progress = 0;
        for (tagDAGNODE *nb = gb->head; nb; nb = nb->next) {
            Tuple *before, *moved;
            if (nb->tup->kind == KIND_LABEL) {
                before = nb->tup->prev;
                Tuple::MoveBefore(gb->anchor ? gb->anchor : label, nb->tup);
                moved = nb->tup;
                gb->anchor = moved;
                progress = 1;
                FgDagMoveUserLabels(before, moved, &gb->anchor);
                FgDagRemoveFromReadyList(gb, nb);
                FgDagUseTailNode(gb, nb);
                continue;
            }
            tagDAGNODE *na;
            for (na = ga->head; na; na = na->next) {
                if (na->tup->kind == KIND_LABEL) {
                    before = na->tup->prev;
                    Tuple::MoveBefore(ga->anchor ? ga->anchor : branch, na->tup);
                    moved = na->tup;
                    ga->anchor = moved;
                    progress = 1;
                    FgDagMoveUserLabels(before, moved, &ga->anchor);
                    FgDagRemoveFromReadyList(ga, na);
                    FgDagUseTailNode(ga, na);
                    ga->moved |= 1;
                    continue;
                }
                if (FgMdInstrsMatch(nb->tup, na->tup) && na->tup->opcode != OP_577)
                    break;
            }
            if (!na)
                continue;
            merged = 1;
            before = nb->tup->prev;
            Tuple::MoveBefore(gb->anchor ? gb->anchor : label, nb->tup);
            moved = nb->tup;
            gb->anchor = moved;
            FgDagMoveUserLabels(before, moved, &gb->anchor);
            FgDagRemoveFromReadyList(gb, nb);
            FgDagUseTailNode(gb, nb);
            before = na->tup->prev;
            Tuple::MoveBefore(ga->anchor ? ga->anchor : branch, na->tup);
            moved = na->tup;
            ga->anchor = moved;
            ga->moved |= FgDagMoveUserLabels(before, moved, &ga->anchor) & 1;
            FgDagRemoveFromReadyList(ga, na);
            FgDagUseTailNode(ga, na);
            progress = 1;
        }
    } while (progress);
    if (!merged)
        return 0;

    Tuple *lastA = ga->anchor->prev;
    Tuple *lastB = gb->anchor->prev;
    if (tls_0.profileMode == 2)
        PogoFgFixMerge(lastA->next, branch, lastB, label, 0);
    if (ga->moved & 1) {
        FgRelocateLabelsForMerge(lastA, branch, lastB, label, -1, 1);
        FgRemoveDeadRelocatedLabels();
    }
    FgMergeInterferenceInfo(lastA->next, branch->prev, lastB->next, label->prev, 0);
    if (tls_0.field_1077c) {
        if (!Tuple::FindAnAdjacentLabel(lastB))
            PogoOptExtendCodesegAfterTuple(lastB);
    }
    Tuple *target = Tuple::FindOrMakeAnAdjacentLabel(lastB);
    Tuple::ReplaceBranchTarget(branch, target, 0);
    Tuple::RemoveRange(lastA->next, branch);
    return 1;
}
