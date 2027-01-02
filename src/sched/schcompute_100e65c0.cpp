// Give every node of the DAG its static priority before scheduling starts.
#include "dagnode.h"
#include "tuple.h"
#include "context.h"
struct tagDAGNODE;




struct tagDAGGRAPH {
    tagDAGNODE *first;
    tagDAGNODE *last;
};

struct PairingHeuristics {
    short field_0;
    short field_2;
    short field_4;
    short field_6;
    short field_8;
    short field_a;
    short field_c;
};

void __fastcall SchmdFindCBranchDep(tagDAGNODE *first, tagDAGNODE *last);
int __fastcall SchmdDepIsBreakable(tagDAGEDGE *edge);
unsigned __fastcall SchHeurVal(unsigned v, int n);
void __fastcall DagMakeBackwardControlDep(tagDAGNODE *node);

// SchHeurVal, inlined for the five terms of the sum: a negative count shifts right.
static __forceinline unsigned weighted(unsigned value, int shift)
{
    return shift >= 0 ? value << shift : value >> -shift;
}

// @ 0x100e65c0 forced 0,6,7,8,9,10,11,12,13,14,15,17,18,22,19,20,21,1,5,2,3,4,23,24,26,27,29,30,32,33,35,36,38,39,41,42,40,16,25,28,31,34,37; conv ?SchmdFindCBranchDep@@YIXPAUtagDAGNODE@@0@Z dead=0; order 9 3 < 1 < 5 < 2
void __fastcall SchComputeStaticPriority(tagDAGGRAPH *g)
{
    tagDAGNODE *first = g->first;
    tagDAGNODE *last = g->last;
    SchmdFindCBranchDep(first, last);
    last->field_38 = 0;

    // Count the longest path from each node to the end of the graph.
    for (tagDAGNODE *node = last->prev; node != first->prev; node = node->prev) {
        int best = 0;
        for (tagDAGEDGE *e = node->successors; e; e = e->nextSucc) {
            int d = e->to->field_38 + e->latency;
            if (best < d)
                best = d;
        }
        node->field_38 = (unsigned short)(best + 1);
    }
    first->flags |= 1;

    for (tagDAGNODE *node = first; node != last; node = node->next) {
        if (!tlsContext.beforeRegalloc) {
            for (tagDAGEDGE *e = node->successors; e; e = e->nextSucc)
                SchmdDepIsBreakable(e);
        }
        if (node != first && node->predCount == node->breakablePreds)
            DagMakeBackwardControlDep(node);
        if (node->flags & 1) {
            for (tagDAGEDGE *e = node->successors; e; e = e->nextSucc) {
                tagDAGNODE *dep = e->to;
                if (node->field_38 == dep->field_38 + (e->latency + 1))
                    dep->flags |= 1;
            }
        }

        unsigned flags = node->flags;
        node->heuristic = weighted((flags >> 1) & 1, tlsContext.tls_1140c->field_0) +
                          weighted(node->field_38, tlsContext.tls_1140c->field_2) +
                          weighted(flags & 1, tlsContext.tls_1140c->field_6) +
                          weighted((flags >> 2) & 1, tlsContext.tls_1140c->field_a) +
                          weighted(node->succCount, tlsContext.tls_1140c->field_4);
        unsigned heuristic = node->heuristic;
        if (node->atom && ((unsigned)node->atom->type & 0x1f000) == 0x5000)
            node->heuristic = heuristic + SchHeurVal((flags >> 3) & 1, tlsContext.tls_1140c->field_c);
        node->priority = node->heuristic;
    }
}
