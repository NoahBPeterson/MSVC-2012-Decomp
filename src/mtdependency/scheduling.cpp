// build: ltcg /Ob1
#include "context.h"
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
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x34];
    ScheduleInfo *schedule;
    char field_5c[0x24];
    tagSYMBOL *nextEntry;
    char field_84[0x36];
    long pendingEdges;
    tagSYMLIST *dependencies;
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

// Keep the unused source argument visible to LTCG, as in edgecompleted.cpp.
int MTDependencyGraph::MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *to)
{
    long left = InterlockedDecrement(&to->pendingEdges);
    if (!left)
        g_WorkQueue.value->Enqueue(to);
    return left;
}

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
            InterlockedDecrement(&to->pendingEdges);
        } else {
            link = &edge->next;
        }
    }
    return to->pendingEdges;
}

// @ 0x10093750 forced 0,1,2,3,4,8,5,6,7
void MTDependencyGraph::MarkCompleted(tagSYMBOL *sym)
{
    if (DoOutlineFunctionBookKeeping(sym))
        return;
    for (tagSYMLIST *edge = sym->dependencies; edge; edge = edge->next)
        MarkEdgeCompleted(sym, edge->symbol);
    // Load the flag separately before testing the symbol.
    bool track = trackInstantiation;
    if (!track)
        return;
    if (sym->flags & 0x400000) {
        tagSYMBOL *next = FindNextEntryMarkedForInstantiation(sym->nextEntry);
        if (next)
            MarkEdgeCompleted(sym, next);
    }
}
