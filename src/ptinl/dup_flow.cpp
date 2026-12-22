// build: ltcg
#include "tuple.h"
struct tagGRAPHEDGE;
struct tagGRAPHNODE {
    char field_0[12];
    tagGRAPHEDGE *succs;
};
struct tagGRAPHEDGE {
    tagGRAPHEDGE *next;
    char field_4[8];
    tagGRAPHNODE *to;
};
struct tagBLOCK;
struct tagARC {
    tagARC *nextSucc, *nextPred;
    tagBLOCK *from;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *preds;
    char field_c[12];
    unsigned flags;
    Tuple *first, *last;
    char field_24[0x94];
    int number;
};
// The linked graph lookup leaves both argument registers live.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to)
{
    tagGRAPHEDGE *edge = from->succs;
    while (edge && edge->to != to)
        edge = edge->next;
    return edge;
}
tagBLOCK *FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
void PtInlRedirectDeadCondBranches(tagBLOCK *, tagBLOCK *, tagBLOCK *);
void PtInlRedirect(tagFUNC *, tagARC *, tagBLOCK *);

// @ 0x10044b70 forced 0,4,5,7,8,9,10,11,12,13,14,15,1,2,3,6
void PtInlFixDupBlockFlow(tagFUNC *func, tagBLOCK *block)
{
    tagBLOCK *prev = block->prev;
    tagBLOCK *before = prev->prev;
    if ((before->flags & 1) && GrFindEdge((tagGRAPHNODE *)before, (tagGRAPHNODE *)block)) {
        tagBLOCK *split = FgBreakFallThrough(before, block, before->last->prev, func);
        if (split)
            split->flags |= 1;
    }
    tagBLOCK *next = block->next;
    while (next && next->number == -1)
        next = next->next;
    if (next && GrFindEdge((tagGRAPHNODE *)block, (tagGRAPHNODE *)next)) {
        Tuple *last = prev->last;
        tagBLOCK *split = FgBreakFallThrough(prev, next, last->prev, func);
        if (split) {
            split->flags |= 2;
            PtInlRedirectDeadCondBranches(prev, next, split);
        }
    }
    for (tagARC *arc = block->preds; arc;) {
        tagARC *following = arc->nextPred;
        if (arc->from->flags & 2)
            PtInlRedirect(func, arc, prev);
        arc = following;
    }
}
