// build: /Oi
#include "block.h"
#include "tuple.h"
#include <string.h>

struct Segment {
    int field_0;
    const char *name;
};
struct tagCALLGRAPHNODE;
struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;
    unsigned flags;
};
struct CallEdge {
    CallEdge *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;
    int field_10;
    unsigned char flags;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    CallEdge *calls;
    char field_10[0x92];
    Segment *segment;
    char field_a6[0x56];
    unsigned flags;
};
#pragma pack(pop)
struct FlowGraph {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    FlowGraph *graph;
};
int InlIsNormalCall(Tuple *);
tagSYMBOL *GetCandidateEntry(Tuple *);

// @ 0x101aa770 forced 0,14,1,13,2,12,3,11,15,4,5,6,7,8,9,10; frame align pad
void PtInlMarkInlinedCallees(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        if (!(b->flags & 1))
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (t->kind != 0xe || !InlIsNormalCall(t))
                continue;
            tagSYMBOL *sym = GetCandidateEntry(t);
            for (CallEdge *edge = func->symbol->node->calls; edge; edge = edge->next) {
                if (edge->callee == sym->node) {
                    edge->flags |= 2;
                    break;
                }
            }
        }
    }
}

// @ 0x101b1240 forced 0,7,8,1,2,6,10,11,3,9/4,5
int PtInlCGCycle(tagCALLGRAPHNODE *target, tagCALLGRAPHNODE *node, tagCALLGRAPHNODE *start)
{
    for (CallEdge *edge = node->calls; edge; edge = edge->next) {
        tagCALLGRAPHNODE *callee = edge->callee;
        if (callee == target)
            return 1;
        if ((callee->flags & 0x100) && (edge->flags & 2) &&
            (callee == start || PtInlCGCycle(target, callee, start)))
            return 1;
    }
    return 0;
}

// @ 0x101a9190 forced 0,2,3,4,5,1,15,16/6,7,8,9,10,11,12,13,14
int PtInlCGPathMixesSegments(tagCALLGRAPHNODE *from, tagCALLGRAPHNODE *to)
{
    if (to->symbol->flags & 0x2080)
        return 0;
    Segment *a = from->segment;
    if (a == (Segment *)-1)
        return 1;
    Segment *b = to->segment;
    if (b == (Segment *)-1)
        return 1;
    if (!a)
        return b != 0;
    if (!b || strcmp(a->name, b->name))
        return 1;
    return 0;
}
