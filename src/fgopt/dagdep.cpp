#include "dagnode.h"


struct tagFGDAGGRAPH;
struct tagGRAPH;
struct tagGRAPHEDGE;
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);

// @ 0x101b2660 exact
void __fastcall FgDagRemoveDep(tagFGDAGGRAPH *graph, tagDAGEDGE *edge)
{
    edge->from->succCount--;
    edge->to->predCount--;
    GrDeleteEdge((tagGRAPH *)graph, (tagGRAPHEDGE *)edge);
}
