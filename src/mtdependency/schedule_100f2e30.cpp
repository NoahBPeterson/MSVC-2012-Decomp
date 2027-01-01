// build: ltcg /Ob1
#include "context.h"
#include "fesymbol.h"
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
struct IncomingEdge {
    IncomingEdge *next;
    char field_4[8];
    tagSYMLIST *source;
};
#pragma pack(push, 1)
struct ScheduleInfo {
    char field_0[0xc];
    IncomingEdge *incoming;
    char field_10[0xbf];
    unsigned size;
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<unsigned, ValidateNoWorkerWrite> MTSchedLimit;
template<class T> class WorkQueueBase {
public:
    void Enqueue(T);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {};
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);
class MTDependencyGraph {
    tagSYMBOL *first;
    unsigned field_4;
    volatile bool trackInstantiation;
    bool scheduled;
    bool DoOutlineFunctionBookKeeping(tagSYMBOL *);
    int MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *);
    int RemoveEdge(tagSYMBOL *, tagSYMBOL *);
    static tagSYMBOL *FindNextEntryMarkedForInstantiation(tagSYMBOL *);
public:
    void MarkCompleted(tagSYMBOL *);
    void Schedule();
};

// The linked RemoveEdge does not use its graph receiver.
int MTDependencyGraph::RemoveEdge(tagSYMBOL *from, tagSYMBOL *to)
{
    tagSYMLIST **link = &from->dependencies;
    while (*link) {
        tagSYMLIST *edge = *link;
        if (edge->symbol == to) {
            *link = edge->next;
            edge->next = tlsContext.freeSymLists;
            tlsContext.freeSymLists = edge;
            InterlockedDecrement((volatile long *)&to->pendingEdges);
        } else {
            link = &edge->next;
        }
    }
    return to->pendingEdges;
}

// @ 0x100f2e30 forced 0,1,3,4,5,10,11,12,13,6,7,2/8,9
void MTDependencyGraph::Schedule()
{
    if (scheduled)
        return;
    unsigned limit = 24000;
    if (MTSchedLimit.value)
        limit = MTSchedLimit.value;
    for (tagSYMBOL *sym = first; sym; sym = sym->nextEntry) {
        ScheduleInfo *info = (ScheduleInfo *)sym->node;
        if (info && info->size > limit) {
            for (IncomingEdge *edge = info->incoming; edge; edge = edge->next)
                RemoveEdge(edge->source->symbol, sym);
        }
    }
}

int MTDependencyGraph::MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *to)
{
    long left = InterlockedDecrement((volatile long *)&to->pendingEdges);
    if (!left)
        g_WorkQueue.value->Enqueue(to);
    return left;
}
