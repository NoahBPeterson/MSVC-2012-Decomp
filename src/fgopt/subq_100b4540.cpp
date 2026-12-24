// build: ltcg
// FgTryHeadMerge: the code after a conditional jump and the code after its label start the same way: moves the equal
// instructions of both to the front of their blocks and merges them before the jump, where they do not disturb it.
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
    char field_4[4];
};
struct tagFGDAGGRAPH : tagDAGGRAPH {
    tagDAGNODE *head;     // 0x08: the nodes that are ready
    tagDAGNODE *tail;     // 0x0c
    char field_10[0x28];
    Tuple *anchor;        // 0x38: the last tuple moved to the front
    unsigned char moved;  // 0x3c
};
#pragma pack(push, 1)
struct BranchTargetSym {  // the symbol of a branch's target operand
    char field_0[0x37];
    Tuple *label;         // 0x37
};
#pragma pack(pop)

struct MdRegisters {
    char field_0[0x89e4];
    char conditionCodes[4];   // 0x89e4: the symbol of the flags register
};

// The thread's block, defined whole: the link of this one file then gives its members their offsets in the original.
struct ThreadBlock {
    char field_0[0x1073c];
    int profileMode;      // 0x1073c: 1: the profile is being collected
    char field_10740[0xcb4];
    MdRegisters *registers;   // 0x113f4
};
__declspec(thread) ThreadBlock tls_0;

Tuple *__fastcall FgDagFindEndTuple(Tuple *, Tuple *);
unsigned char __fastcall FgOnePathToLabel(Tuple *);
void __fastcall FgDagInitializeGraphHelper(tagFGDAGGRAPH *, int);
void __fastcall DagBuildGraph(tagDAGGRAPH *, Tuple *, Tuple *);
void __fastcall FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *);
void __fastcall FgDagUseHeadNode(tagFGDAGGRAPH *, tagDAGNODE *);
unsigned char __fastcall FgTupInterferesWithJcc(Tuple *, Tuple *);
unsigned char __fastcall FgTupInterferesWithCCSetter(tagDAGNODE *, tagDAGNODE *, Tuple *);
unsigned char __fastcall FgMdInstrsMatch(Tuple *, Tuple *);
int __fastcall FgDagMoveUserLabels(Tuple *, Tuple *, Tuple **);
void __fastcall FgDoHeadMerge(tagFGDAGGRAPH *, tagFGDAGGRAPH *, Tuple *, Tuple *, Tuple *);

// The body of readylist.cpp: the link sees that it leaves ecx and edx alone.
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

// @ 0x100b4540 forced 0,2,1,45,3,4,5,6,7,8,10,11,12,13,14,15,16,17,28,29,30,31,32,33,34,35,41,44,18,19,23,24,25,26,27,36,39,40~,42,43,21,22,20,9,37,38; frame align pad
int __fastcall FgTryHeadMerge(Tuple *jcc, tagFGDAGGRAPH *ga, tagFGDAGGRAPH *gb, int *init)
{
    int merged = 0;
    if (tls_0.profileMode == 1)
        return 0;
    Tuple *label = ((BranchTargetSym *)jcc->src->sym)->label;
    if (!FgOnePathToLabel(label))
        return 0;
    Tuple *endA = FgDagFindEndTuple(jcc, 0);
    if (endA == jcc)
        return 0;
    Tuple *endB = FgDagFindEndTuple(label, jcc);
    if (endB == label)
        return 0;
    FgDagInitializeGraphHelper(ga, *init);
    DagBuildGraph(ga, jcc->next, endA);
    FgDagRemoveUserLabelNodes(ga);
    FgDagUseHeadNode(ga, ga->first);
    FgDagInitializeGraphHelper(gb, *init);
    DagBuildGraph(gb, label->next, endB);
    FgDagRemoveUserLabelNodes(gb);
    FgDagUseHeadNode(gb, gb->first);
    *init = 0;

    // First before the instruction that sets the flags, if it is the one before the jump; then before the jump.
    Tuple *insertAt = jcc->prev;
    int beforeSetter;
    if ((insertAt->flags & TUPLE_IS_INSTR) && FgTupInterferesWithJcc(insertAt, jcc) &&
        !Tuple::FindSrcRegInterf(insertAt, (tagSYM *)tls_0.registers->conditionCodes))
        beforeSetter = 1;
    else {
        insertAt = jcc;
        beforeSetter = 0;
    }
    int progress;
    do {
        progress = 0;
        int blocked = 0;
        for (tagDAGNODE *na = ga->head; na; na = na->next) {
            tagDAGNODE *nb;
            for (nb = gb->head; nb; nb = nb->next)
                if (FgMdInstrsMatch(na->tup, nb->tup))
                    break;
            if (!nb)
                continue;
            if (beforeSetter) {
                if (FgTupInterferesWithCCSetter(na, nb, insertAt)) {
                    blocked = 1;
                    continue;
                }
            } else if (FgTupInterferesWithJcc(na->tup, jcc)) {
                FgDagRemoveFromReadyList(ga, na);
                FgDagRemoveFromReadyList(gb, nb);
                continue;
            }
            Tuple *before = na->tup->prev;
            Tuple::MoveAfter(ga->anchor ? ga->anchor : jcc, na->tup);
            Tuple *first = na->tup;
            ga->anchor = first;
            FgDagMoveUserLabels(before, first, 0);
            FgDagRemoveFromReadyList(ga, na);
            FgDagUseHeadNode(ga, na);
            before = nb->tup->prev;
            Tuple::MoveAfter(gb->anchor ? gb->anchor : label, nb->tup);
            Tuple *second = nb->tup;
            gb->anchor = second;
            gb->moved |= FgDagMoveUserLabels(before, second, 0) & 1;
            FgDagRemoveFromReadyList(gb, nb);
            FgDagUseHeadNode(gb, nb);
            progress = 1;
        }
        if (beforeSetter && !progress && blocked) {
            if (ga->anchor && gb->anchor) {
                FgDoHeadMerge(ga, gb, jcc, label, insertAt);
                gb->anchor = 0;
                ga->anchor = 0;
                merged = 1;
            }
            insertAt = jcc;
            beforeSetter = 0;
            progress = 1;
        }
    } while (progress);
    if (ga->anchor && gb->anchor) {
        FgDoHeadMerge(ga, gb, jcc, label, insertAt);
        return 1;
    }
    return merged;
}
