#include "tuple.h"
#include "context.h"

struct tagARC {
    tagARC *nextOutgoing;
    tagARC *nextIncoming;
    tagBLOCK *source;
    tagBLOCK *sink;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[8];
    unsigned flags;
    Tuple *first;
    Tuple *end;
};
enum { Entry = 1 };
struct FlowGraph { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
    char field_c[0xd8];
    unsigned flags, flags2;
};
void PtInlCopyExprToAllSuccs(Tuple *, tagBLOCK *, tagBLOCK *);
Tuple *SduMoveExpr(Tuple *);
void SduRemoveTree(Tuple *);

// @ 0x1017d800 forced 0,4,1,2,3,5
tagBLOCK *PtInlUniqueEntryPred(tagBLOCK *block)
{
    tagBLOCK *pred = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming)
        if (arc->source->flags & Entry)
            pred = arc->source;
    return pred;
}

// @ 0x1017d730 forced 0,1,4,5,2,6,3,7,8
int PtInlBlockNotRealRmdrEntry(tagBLOCK *block)
{
    if (!(block->flags & Entry))
        for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming)
            if (arc->source->flags & Entry)
                return 0;
    return 1;
}

// @ 0x1017d7d0 forced 0,4,5,1,2,3,7,8,6
int PtInlUnsafeSuccessors(tagBLOCK *block)
{
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOutgoing) {
        tagARC *incoming = arc->sink->incoming;
        if (incoming && incoming->nextIncoming)
            return 1;
    }
    return 0;
}

// @ 0x1017d4b0 forced 0,10,11,13,1,2,6,7,3,5,4,8,9,12
tagBLOCK *PtInlCodeMotionPred(tagBLOCK *block)
{
    tagBLOCK *pred = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming) {
        if (pred)
            return 0;
        pred = arc->source;
        for (tagARC *out = pred->outgoing; out; out = out->nextOutgoing) {
            if (block != out->sink && (out->sink->flags & Entry)) {
                pred = 0;
                break;
            }
        }
    }
    return pred;
}

// @ 0x1017fea0 forced 0,7,8,1,2,3,6,4,9,5,10,11
int PtInlFindRmdrEntry(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (!(block->flags & Entry))
            continue;
        tagARC *arc = block->outgoing;
        if (arc && arc->nextOutgoing) {
            for (; arc; arc = arc->nextOutgoing)
                if (!(arc->sink->flags & Entry))
                    return 1;
        }
    }
    return 0;
}

// @ 0x1017de80 exact
Tuple *PtInlMoveExprToAllSuccs(Tuple *expr, tagBLOCK *block, tagBLOCK *except)
{
    Tuple *next = expr->next;
    PtInlCopyExprToAllSuccs(expr, block, except);
    SduMoveExpr(expr);
    expr->next = next;
    SduRemoveTree(expr);
    return next;
}

// @ 0x10181350 forced 0,4,1,3,5,7,8,2,6; speed off
int PtInlIsConstantExpr(Tuple *expr)
{
    for (Tuple *src = expr->src; src; src = src->next) {
        unsigned kind = 1u << src->kind;
        if (!(kind & 0x180) && !(kind & 0x18))
            return 0;
    }
    return 1;
}

// @ 0x1017e0a0 exact
void PtInlClearFuncAttribs(tagFUNC *func)
{
    CContext *state = &tlsContext;
    __assume(state != 0);                 // keeps the original's `add eax, 8` (docs/codegen.md, Thread-local state)
    if (state->compilingInlinee)
        func->flags &= ~0x1200000u;
    func->flags &= ~0x98c0u;
    func->flags2 &= ~0x20138u;
}
