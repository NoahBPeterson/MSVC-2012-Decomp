// @ 0x100fc8a0 open 86%
// Process the direct calls of a call graph node into the work list (ecg.obj).
#include "pool.h"
#include <list>

struct tagSYMBOL;
struct WorkItem;
struct tagCALLGRAPHNODE;

void ECGAddToWorkList(std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > &worklist, tagSYMBOL *symbol, int indirect);

// A direct call edge of the node.
struct CallEdge {
    int field_0;
    tagSYMBOL *symbol; // 0x04
};

// One entry of the node's direct call list.
struct DirectCall {
    DirectCall *next;    // 0x00
    int field_4;
    int field_8;
    CallEdge *edge;      // 0x0c
    int field_10;
    unsigned char flags; // 0x14
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next; // 0x00
    tagSYMBOL *symbol;      // 0x04
    int field_8;
    DirectCall *calls;      // 0x0c
};

void ECGProcessDirectCalls(tagCALLGRAPHNODE *node, std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > &worklist)
{
    for (DirectCall *call = node->calls; call; call = call->next) {
        unsigned char indirect = ~call->flags;
        ECGAddToWorkList(worklist, call->edge->symbol, (indirect >> 2) & 1);
    }
}
