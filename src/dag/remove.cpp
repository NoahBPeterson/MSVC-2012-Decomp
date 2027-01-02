// Removing a dependence edge and updating the counters at its ends.
#include "dagnode.h"
#include "context.h"
struct tagGRAPH;

struct tagGRAPHEDGE;
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);

void __fastcall DagRemoveDep(tagDAGEDGE *edge);

// @ 0x100e64d0 exact
void __fastcall DagRemoveDep(tagDAGEDGE *edge)
{
    edge->from->succCount--;
    edge->to->predCount--;
    if (edge->flags & 0x1f)
        edge->to->breakablePreds--;
    GrDeleteEdge(((tagGRAPH *&)tlsContext.graph), (tagGRAPHEDGE *)edge);
    tlsContext.nEdges--;
}
