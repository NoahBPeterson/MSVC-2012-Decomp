// build: ltcg
// Reordering blocks and restoring scope exits share the same graph links.
// A following graph routine separates the cold inversion path at link time.
#include "tuple.h"

struct tagARC;
struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    tagBLOCK *nextDFO;
    char field_14[8];
    Tuple *marker, *last;
    char field_24[0xac - 0x24];
    tagLOOP *loop;
    char field_b0[12];
    unsigned char field_bc;
    char field_bd[0x13];
    unsigned __int64 count;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last, *firstDFO;
    int field_c;
    int pool;
    int field_14;
    int size;
    int field_1c;
    tagARC *freeArc;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0x48 - 0xc];
    unsigned lineBase;
};

// As in queries.cpp, this walk preserves edx across the call.
__declspec(noinline) Tuple *FgFindLastTuple(tagBLOCK *block)
{
    Tuple *t = block->marker->next;
    while (t->next->kind != KIND_BLOCK)
        t = t->next;
    return t;
}
tagBLOCK *FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
void FgMoveBlock(tagBLOCK *, tagBLOCK *, tagFUNC *);
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;
};

__declspec(noinline) int LgIsParentLoop(tagLOOP *loop, tagLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}
void LgInvertBreak(tagBLOCK *, tagLOOP *, tagFUNC *);

// @ 0x10107f80 forced 0,3,4,5,6,8,9,10,19,20,21,26,7,11,12,13,14,1,2,22,23,24,25/15,16,17,18; frame align pad
void FgChangeNextToDFOEx(tagFUNC *func, int keepExit)
{
    tagFLOWGRAPH *graph = func->graph;
    tagBLOCK *last = graph->last;
    graph->first = 0;
    Tuple *savedEnd = last->last;
    tagBLOCK *exitBlock = 0;
    if (keepExit) {
        Tuple *exitTuple = Tuple::FindPrevOpcode(func->graph->last->last, 0x597);
        if (exitTuple)
            exitBlock = Tuple::FindBlock(exitTuple);
    }
    if (!exitBlock)
        exitBlock = last;

    for (tagBLOCK *b = graph->firstDFO; b; b = b->nextDFO) {
        tagBLOCK *next = graph->first;
        if (!next)
            graph->last = b;
        graph->first = b;
        tagBLOCK *oldNext = b->next;
        if (oldNext == next) {
            if (next)
                next->prev = b;
            continue;
        }
        b->next = next;
        Tuple *tail = FgFindLastTuple(b);
        if (next) {
            Tuple *marker = next->marker;
            next->prev = b;
            b->last = marker;
            tail->next = marker;
            marker->prev = tail;
        }
        if (FgBreakFallThrough(b, oldNext, tail, func) && b->loop &&
            !LgIsParentLoop(oldNext->loop, b->loop) && !tail->dst && tail->opcode != 0x54d)
            LgInvertBreak(b, b->loop, func);
    }
    if (last != graph->last) {
        tagBLOCK *prev = exitBlock->prev;
        if (prev && prev->next == exitBlock) {
            Tuple *before = last->last->prev;
            FgMoveBlock(prev, last->next, func);
            last->last = savedEnd;
            before->next = savedEnd;
            savedEnd->prev = before;
        }
        last->next = 0;
        FgMoveBlock(graph->last, exitBlock, func);
        graph->last = last;
    }
}

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    unsigned flags;
    int field_14;
    unsigned __int64 count;
    unsigned char field_20;
    int field_24;
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *label;
};
#pragma pack(pop)
struct ScopeExit {
    int field_0;
    ScopeExit *next;
    char field_8[0x10];
    Tuple *label;
};
struct ScopeState {
    char field_0[0xdd48];
    long top;
};
__declspec(thread) ScopeState tls_0;
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
char *getmem(unsigned pool, unsigned size);
// Matched in src/fg/addarc.cpp; its body is here because this function's registers follow from it.
__declspec(noinline) tagARC *FgAddArc(tagFUNC *func, tagBLOCK *source, tagBLOCK *dest)
{
    tagFLOWGRAPH *graph = func->graph;
    tagARC *arc = graph->freeArc;
    if (!arc)
        arc = (tagARC *)getmem(graph->pool, graph->size);
    else
        graph->freeArc = arc->nextOut;
    arc->nextOut = source->outgoing;
    arc->nextIn = dest->incoming;
    arc->source = source;
    arc->destination = dest;
    source->outgoing = arc;
    dest->incoming = arc;
    arc->flags = 0;
    arc->field_20 = 0;
    arc->count = 0;
    arc->field_24 = -1;
    return arc;
}
// A stand-in for FgGetNextScopeExit (0x101abaa0, src/fgopt/scopeexit.cpp has the function itself): it reads and
// writes through its pointer parameters and keeps none of them, which is what the caller's code depends on.
__declspec(noinline) Tuple *FgGetNextScopeExit(Tuple **at, long *scope, tagARC **arc, Tuple **exit)
{
    Tuple *t = *at;
    while (t->kind != 0x19)
        t = t->next;
    *at = t->src;
    *scope = t->field_3c;
    if (exit)
        *exit = t;
    if (arc)
        *arc = 0;
    return t;
}
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
struct tagGRAPHNODE {
    char field_0[0xc];
    tagGRAPHEDGE *outgoing;
};
struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextOut;
    char field_4[8];
    tagGRAPHNODE *sink;
};
// Leaves edx alone, which its callers here use (src/graph/links.cpp has the function itself).
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *source, tagGRAPHNODE *sink)
{
    for (tagGRAPHEDGE *edge = source->outgoing; edge; edge = edge->nextOut)
        if (edge->sink == sink)
            return edge;
    return 0;
}

// A second caller, so that the link does not drop the two arguments that are always 0 here.
Tuple *AnotherScopeExitCaller(Tuple **at, long *scope, tagARC **arc, Tuple **exit)
{
    Tuple *t = FgGetNextScopeExit(at, scope, arc, exit);
    return t->next;
}

static __forceinline tagARC *FindArc(tagBLOCK *from, tagBLOCK *to)
{
    return (tagARC *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
}

static __forceinline tagBLOCK *LabelBlock(Tuple *label)
{
    return (tagBLOCK *)label->field_28;
}

// The scope outside every scope of the function.
static __forceinline long TopScope()
{
    long *top = &tls_0.top;
    __assume(top != 0);
    return *top;
}

// @ 0x101c20a0 forced frame align pad
void FgUnFixScopeGotoFlow(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        Tuple *branch = b->last->prev;
        if (branch->opcode != 0x54b && branch->opcode != 0x54c)
            continue;
        tagARC *original = b->outgoing;
        tagBLOCK *from = b;
        Tuple *label = branch->src->sym->label;
        long scope = Tuple::FindPrevOpcode(branch, 0x578)->field_3c;
        while (scope != TopScope()) {
            tagBLOCK *start = LabelBlock(label);
            tagARC *edge = FgAddArc(func, from, start);
            edge->field_20 = 1;
            edge->count = original->count;
            Tuple *end = FgGetNextScopeExit(&label, &scope, 0, 0);
            from = LabelBlock(end->next)->prev;
            for (tagBLOCK *p = start; ; p = p->next) {
                p->count += original->count;
                if (p == from)
                    break;
                edge = p->outgoing;
                if (!edge || edge->nextOut)
                    edge = FindArc(p, p->next);
                edge->count += original->count;
            }
        }
        GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)original);
    }
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        Tuple *branch = b->last->prev;
        if (branch->opcode != 0x551)
            continue;
        Tuple *label = (Tuple *)branch->field_3c;
        if (label)
            FindArc(b, LabelBlock(label))->flags |= 1;
        for (ScopeExit *item = (ScopeExit *)branch->field_40; item; item = item->next) {
            tagBLOCK *dest = LabelBlock(item->label);
            tagARC *edge = FindArc(b, dest);
            if (!edge || (edge->flags & 1)) {
                edge = FgAddArc(func, b, dest);
                edge->field_20 = b->field_bc;
                edge->count = 0;
            }
            edge->flags |= 1;
        }
    }
}
