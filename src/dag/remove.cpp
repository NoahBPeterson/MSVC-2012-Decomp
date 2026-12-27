// Removing a dependence edge and updating the counters at its ends.
#include "context.h"
struct tagGRAPH;
struct tagDAGNODE {
    char fill_0[0x24];                   // 0 .. 0x23
    unsigned short count24;              // 0x24
    unsigned short count26;              // 0x26
    unsigned short count28;              // 0x28
};

struct tagDAGEDGE {
    char fill_0[8];                      // 0 .. 7
    tagDAGNODE *from;                    // 8
    tagDAGNODE *to;                      // 0xc
    char fill_10[6];                     // 0x10 .. 0x15
    unsigned char flags;                 // 0x16
};

struct tagGRAPHEDGE;
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);

void __fastcall DagRemoveDep(tagDAGEDGE *edge);

// @ 0x100e64d0 exact
void __fastcall DagRemoveDep(tagDAGEDGE *edge)
{
    edge->from->count26--;
    edge->to->count24--;
    if (edge->flags & 0x1f)
        edge->to->count28--;
    GrDeleteEdge(((tagGRAPH *&)tlsContext.graph), (tagGRAPHEDGE *)edge);
    tlsContext.nEdges--;
}
