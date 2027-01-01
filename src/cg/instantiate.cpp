// build: ltcg /Ob1
#include "callgraph.h"
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned attributes;
    char field_3f[0x15];
    int field_54;
    tagCALLGRAPHNODE *node;
    unsigned instantiationFlags;
    char field_60[0x5a];
    long pendingEdges;
};
#pragma pack(pop)
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
template<class T> class WorkQueueBase {
public:
    void Enqueue(T);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {};
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);
class MTDependencyGraph {
    int MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *);
public:
    void MarkForInstantiation(tagSYMBOL *);
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
int SSMarkIsInstantiate(tagSYMBOL *);

// @ 0x100f18a0 forced 0,1,6,14,7,8,13,9,10,12,11/2,3,4,5; speed off
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate)
{
    if (sym->instantiationFlags & 0x20)
        return;
    if (Ltcg.value && !propagate) {
        if (sym->field_54 && (sym->attributes & 0x20000))
            g_MTDependencyGraph.value->MarkForInstantiation(sym);
        return;
    }
    g_MTDependencyGraph.value->MarkForInstantiation(sym);
    if (CGnodes.value && sym->node) {
        for (tagCALLGRAPHEDGE *e = sym->node->callees; e; e = e->next) {
            tagSYMBOL *target = e->callee->symbol;
            if (!(target->attributes & 0x400) && !(target->instantiationFlags & 0x20))
                CgMarkInstantiateAndPropagate(target, propagate);
        }
    }
}

int MTDependencyGraph::MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *to)
{
    long left = InterlockedDecrement(&to->pendingEdges);
    if (!left)
        g_WorkQueue.value->Enqueue(to);
    return left;
}

// As in mtdependency/ready.cpp, the graph itself is unused by the linked call.
__declspec(noinline) void MTDependencyGraph::MarkForInstantiation(tagSYMBOL *sym)
{
    if (SSMarkIsInstantiate(sym) && g_WorkQueue.value)
        MarkEdgeCompleted(0, sym);
}
