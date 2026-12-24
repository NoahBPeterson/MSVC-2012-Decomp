// build: ltcg
// @ 0x101cd6c0 open 94% schedule: the edge argument is not loaded into ecx at the top, and the callee-edge loop is entered by a jump to its test (a counts line keeps the test on top but stops the vector members from inlining)
// RestrictSolver::PropagateToCaller from ip-restrict.obj: when a node's restrictness edges change, queue the node
// and its valid real callees for the bottom-up pass.
#include "pool.h"
#include <vector>

struct tagCALLGRAPHEDGE;

namespace InterProceduralRestrictAnalysis {
class RestrictToRestrictDependencyEdge {
public:
    bool UpdateRestrictness();
};
}

typedef std::vector<InterProceduralRestrictAnalysis::RestrictToRestrictDependencyEdge *,
    UTCPoolAllocator<45, InterProceduralRestrictAnalysis::RestrictToRestrictDependencyEdge *> > DependencyList;
struct RestrictInfo {
    char field_0[0x14];
    DependencyList *dependencies;                   // +0x14
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xc];
    tagCALLGRAPHEDGE *callees, *callers;
    char field_14[0x82];
    RestrictInfo *restrict_info;                    // +0x96
};
#pragma pack(pop)
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *nextCallee, *nextCaller;
    tagCALLGRAPHNODE *caller, *callee;
};

class CallGraph {
public:
#pragma pack(push, 1)
    struct EdgeIterator {
        tagCALLGRAPHNODE *node;
        tagCALLGRAPHEDGE *first, *last;
        unsigned char flags;
        bool operator!=(const EdgeIterator &) const;
        tagCALLGRAPHEDGE *operator*() const;
        void operator++(int);
    };
#pragma pack(pop)
    bool IsValidNode(tagCALLGRAPHNODE *) const;
    EdgeIterator beginRealCalleeEdge(tagCALLGRAPHNODE *);
    EdgeIterator endRealCalleeEdge(tagCALLGRAPHNODE *);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;

// Bodies for the link, which decides from them how the caller below is written: begin and end do not read the
// CallGraph pointer, and the increment does not read its int.
__declspec(noinline) CallGraph::EdgeIterator CallGraph::beginRealCalleeEdge(tagCALLGRAPHNODE *node)
{
    EdgeIterator it;
    it.node = node;
    it.first = node->callees;
    it.last = 0;
    it.flags = 2;
    return it;
}

__declspec(noinline) CallGraph::EdgeIterator CallGraph::endRealCalleeEdge(tagCALLGRAPHNODE *node)
{
    EdgeIterator it;
    it.node = node;
    it.first = it.last = 0;
    it.flags = 2;
    return it;
}

__declspec(noinline) void CallGraph::EdgeIterator::operator++(int)
{
    first = first->nextCallee;
    last = first;
}

namespace InterProceduralSolver {
class CallGraphPass {
public:
    void AppendToBottomUpWorkList(tagCALLGRAPHNODE *);
};
class CallGraphSolver {
protected:
    const char *name;
    CallGraphPass *pass;                            // +8
    bool field_c;
    unsigned field_10;
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool) = 0;
};
}

namespace InterProceduralRestrictAnalysis {
class RestrictSolver : public InterProceduralSolver::CallGraphSolver {
    bool restricted;                                // +0x14
public:
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *node, tagCALLGRAPHEDGE *edge, bool a, bool b);
};

bool RestrictSolver::PropagateToCaller(tagCALLGRAPHNODE *node, tagCALLGRAPHEDGE *edge, bool a, bool b)
{
    if (!edge)
        return false;
    if (a) {
        restricted = false;
        DependencyList *deps = node->restrict_info->dependencies;
        if (deps) {
            for (DependencyList::iterator it = deps->begin(); it != deps->end(); ++it)
                restricted |= (*it)->UpdateRestrictness();
        }
        if (restricted) {
            pass->AppendToBottomUpWorkList(node);
            CallGraph::EdgeIterator i = CallGraphInstance.value->beginRealCalleeEdge(node);
            CallGraph::EdgeIterator e = CallGraphInstance.value->endRealCalleeEdge(node);
            for (; i != e; i++) {
                tagCALLGRAPHNODE *callee = (*i)->callee;
                if (CallGraphInstance.value->IsValidNode(callee))
                    pass->AppendToBottomUpWorkList(callee);
            }
        }
    }
    DependencyList *callerDeps = edge->caller->restrict_info->dependencies;
    if (callerDeps && !callerDeps->empty())
        return restricted;
    return false;
}
}
