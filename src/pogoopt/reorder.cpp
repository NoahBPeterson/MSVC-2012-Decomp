// build: ltcg
// Reordering traces: each next one is the trace most entered from the traces laid out before it.
#include "func.h"
#include "tuple.h"

struct tagTRACE;
struct tagGRAPHNODE;
// An edge of the flow graph.
struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextSucc;
    tagGRAPHEDGE *nextPred;
    tagBLOCK *source;
    tagBLOCK *dest;
    char pad_10[0x18 - 0x10];
    __int64 count;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagGRAPHEDGE *preds;
    tagGRAPHEDGE *succs;
    char pad_10[0x1c - 0x10];
    Tuple *first;
    Tuple *last;
    tagTRACE *trace;
    char pad_28[0xb8 - 0x28];
    unsigned number;
    char pad_bc[0xd0 - 0xbc];
    __int64 count;
};
struct TRACEBLOCK { TRACEBLOCK *next; tagBLOCK *block; };
struct tagTRACE {
    tagTRACE *next;
    TRACEBLOCK *blocks;
    TRACEBLOCK *last;
    int field_c;
    __int64 impact;                 // how often the traces laid out before go to this one
    unsigned flags;                 // bit 1: laid out
};

__declspec(noinline) tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *source, tagGRAPHNODE *dest)
{
    for (tagGRAPHEDGE *edge = ((tagBLOCK *)source)->succs; edge; edge = edge->nextSucc)
        if (edge->dest == (tagBLOCK *)dest)
            return edge;
    return 0;
}

// These two leave edx alone, in which the caller keeps a trace and an opcode.
__declspec(noinline) Tuple *__fastcall Tuple::FindNextOpcodeBB(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode == opcode)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

// Invented: a second caller with a variable opcode, as in pogoopthandlecodeseginfuncentrance.cpp, so that the link
// passes 0x595 instead of building it into the function.
__declspec(noinline) Tuple *FindOpcodeInBlock(Tuple *t, unsigned long opcode)
{
    return Tuple::FindNextOpcodeBB(t, opcode);
}

// Moves a trace from the list to the end of the new order.
__declspec(noinline) void __fastcall PogoOptLayoutTrace(tagTRACE **head, tagTRACE *t, tagTRACE ***tail)
{
    tagTRACE *p = *head;
    if (t == p)
        *head = p->next;
    else {
        while (p->next != t)
            p = p->next;
        p->next = t->next;
    }
    t->flags |= 2;
    tagTRACE **old = *tail;
    *tail = (tagTRACE **)t;
    *old = t;
}

static __forceinline bool HasOpcode595(tagTRACE *t)
{
    for (TRACEBLOCK *n = t->blocks; n; n = n->next)
        if (Tuple::FindNextOpcodeBB(n->block->first, 0x595))
            return true;
    return false;
}

// The trace to put behind the block `last`. One that is entered only from code outside every trace goes first.
static __forceinline tagTRACE *NextTrace(tagTRACE *list, tagBLOCK *last)
{
    for (tagTRACE *t = list; t; t = t->next) {
        t->impact = 0;
        for (TRACEBLOCK *n = t->blocks; n; n = n->next) {
            for (tagGRAPHEDGE *edge = n->block->preds; edge; edge = edge->nextPred) {
                tagBLOCK *source = edge->source;
                if (!source->count)
                    continue;
                if (!source->trace) {
                    if (source->number == 0)
                        return t;
                } else if (source->trace->flags & 2) {
                    t->impact += edge->count;
                }
            }
        }
        // The edge from the end of the order counts twice when it is a branch.
        tagGRAPHEDGE *edge = GrFindEdge((tagGRAPHNODE *)last, (tagGRAPHNODE *)t->blocks->block);
        if (edge && last->last->prev->kind == 0x11 && Tuple::HasBranchLabel(last->last->prev))
            t->impact += edge->count;
    }
    tagTRACE *best = list;
    for (tagTRACE *t = list->next; t; t = t->next)
        if (t->impact > best->impact)
            best = t;
    return best;
}

// @ 0x102158d0 exact
tagTRACE *__fastcall PogoOptReorderTracesImpactAffinityMod(tagFUNC *func, tagTRACE *traces, tagBLOCK *last)
{
    for (tagTRACE *t = traces; t; t = t->next) {
        for (TRACEBLOCK *n = t->blocks; n; n = n->next)
            ;
        t->flags &= ~2;
    }
    tagTRACE *order;
    tagTRACE **tail = &order;
    if (func) {
        // The trace of the first block, then the trace with the 0x595 tuple.
        tagTRACE *entry = 0;
        tagBLOCK *first = func->graph->first->succs->dest;
        for (tagTRACE *t = traces; t; t = t->next)
            for (TRACEBLOCK *n = t->blocks; n; n = n->next)
                if (n->block == first)
                    entry = t;
        PogoOptLayoutTrace(&traces, entry, &tail);
        if (!HasOpcode595(entry)) {
            tagTRACE *t;
            for (t = traces; t; t = t->next)
                if (HasOpcode595(t))
                    break;
            if (t)
                PogoOptLayoutTrace(&traces, t, &tail);
        }
    }
    while (traces) {
        tagTRACE *t = NextTrace(traces, last);
        PogoOptLayoutTrace(&traces, t, &tail);
        last = t->last->block;
    }
    *tail = 0;
    return order;
}
