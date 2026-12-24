// build: ltcg
// @ 0x101cd6c0 forced counts entry=0 bi@21.0=0:0:0 bi@53.0=0:0:0 fill; speed off; prio node last; prio edge last; reg edge ecx; reg this edi
// RestrictSolver::PropagateToCaller from ip-restrict.obj: when a node's restrictness edges change, queue the node
// and its valid real callees for the bottom-up pass.
struct tagCALLGRAPHEDGE;

namespace InterProceduralRestrictAnalysis {
class RestrictToRestrictDependencyEdge {
public:
    bool UpdateRestrictness();
};
}

// std::vector<RestrictToRestrictDependencyEdge *, UTCPoolAllocator<45, ...> >. Its members are written here as
// __forceinline ones: with the counts line of the marker the inliner leaves the library's own as calls.
struct DependencyList {
    typedef InterProceduralRestrictAnalysis::RestrictToRestrictDependencyEdge **iterator;
    iterator first, last, end_of_storage;
    __forceinline iterator begin() { return first; }
    __forceinline iterator end() { return last; }
    __forceinline bool empty() const { return first == last; }
};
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
