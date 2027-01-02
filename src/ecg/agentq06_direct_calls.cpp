// @ 0x100fc8a0 forced frame align pad
// Process the direct calls of a call graph node into the work list (ecg.obj).
#include "callgraph.h"
#include "pool.h"
#include <list>

struct tagSYMBOL;
struct WorkItem;

void ECGAddToWorkList(std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > &worklist, tagSYMBOL *symbol, int indirect);

// A direct call edge of the node.
struct CallEdge {
    int field_0;
    tagSYMBOL *symbol; // 0x04
};

// One entry of the node's direct call list.
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;    // 0x00
    int field_4;
    int field_8;
    CallEdge *edge;      // 0x0c
    int field_10;
    unsigned char flags; // 0x14
};


void ECGProcessDirectCalls(tagCALLGRAPHNODE *node, std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > &worklist)
{
    for (tagCALLGRAPHEDGE *call = node->callees; call; call = call->next) {
        unsigned char indirect = ~call->flags;
        unsigned bits = indirect;
        __assume(bits < 256);           // keeps the zero extension apart from the shift (docs/codegen.md)
        ECGAddToWorkList(worklist, call->edge->symbol, (bits >> 2) & 1);
    }
}
