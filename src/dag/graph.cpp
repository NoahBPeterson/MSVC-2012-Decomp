// Recycling each node and each dependency edge of a scheduling graph.
#include "tuple.h"
#include "context.h"

struct tagDAGNODE;
struct tagDAGEDGE {
    tagDAGEDGE *nextOut, *nextIn;
    tagDAGNODE *producer, *consumer;
};
struct tagDAGNODE {
    tagDAGNODE *prev, *next;
    tagDAGEDGE *incoming, *outgoing;
};
struct tagDAGGRAPH {
    tagDAGNODE *last, *first;
    int field_8, field_c;
    unsigned pool, nodeSize, edgeSize;
    tagDAGNODE *freeNodes;
    tagDAGEDGE *freeEdges;
};
typedef void (__fastcall *DagWalkFn)(tagDAGNODE *);
typedef void (__fastcall *DagDepFn)(tagDAGNODE *, tagDAGNODE *, tagDAGEDGE *, unsigned);
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x1019de00 exact
tagDAGGRAPH *__fastcall DagCreateGraph(DagWalkFn walk, DagDepFn dep)
{
    tagDAGGRAPH *g = (tagDAGGRAPH *)getmem(8, 0x38);
    g->last = 0;
    g->first = 0;
    g->field_8 = 0;
    g->field_c = 0;
    g->freeNodes = 0;
    g->freeEdges = 0;
    g->pool = 8;
    g->nodeSize = 0x44;
    g->edgeSize = 0x18;
    ((int &)tlsContext.nodeFn) = 0;
    ((int &)tlsContext.edgeFn) = 0;
    return g;
}

typedef int (__fastcall *UnitFn)(Tuple *);
typedef int (__fastcall *LatencyFn)(tagDAGNODE *);
int DagGetNoFuncUnit(Tuple *);
int DagGetNoLatency(tagDAGNODE *);
int SchmdInstrFuncUnitID(Tuple *);
int SchmdDagLatency(tagDAGNODE *);

static __forceinline void recycle(tagDAGGRAPH *g, tagDAGNODE *n)
{
    if (n->next)
        n->next->prev = n->prev;
    else
        g->last = n->prev;
    if (n->prev)
        n->prev->next = n->next;
    else
        g->first = n->next;
    n->prev = g->freeNodes;
    g->freeNodes = n;
}

// @ 0x100b62a0 forced 0,1,2,3,4,5,6,9,7,10,11,12,13,21,14,15,17,19,20,22,23,25,26,28,29,30,32,33,31,8,16,18,24,27
void DagInitializeGraph(tagDAGGRAPH *g, int flag)
{
    tagDAGNODE *last = g->last;
    tagDAGNODE *first = g->first;
    for (tagDAGNODE *n = first; n != last; n = n->next) {
        for (tagDAGEDGE *e = n->incoming; e; e = e->nextIn) {
            tagDAGEDGE **p = &e->producer->outgoing;
            while (*p && *p != e)
                p = &(*p)->nextOut;
            *p = e->nextOut;
            p = &e->consumer->incoming;
            while (*p && *p != e)
                p = &(*p)->nextIn;
            *p = e->nextIn;
            e->nextOut = g->freeEdges;
            g->freeEdges = e;
        }
    }
    for (tagDAGNODE *n = first; n != last; n = n->next)
        recycle(g, n);
    if (last)
        recycle(g, last);
    g->last = 0;
    g->first = 0;
    g->field_8 = 0;
    g->field_c = 0;
    if (flag) {
        ((UnitFn &)tlsContext.unitFn) = SchmdInstrFuncUnitID;
        ((LatencyFn &)tlsContext.latencyFn) = SchmdDagLatency;
    } else {
        ((UnitFn &)tlsContext.unitFn) = DagGetNoFuncUnit;
        ((LatencyFn &)tlsContext.latencyFn) = DagGetNoLatency;
    }
}
