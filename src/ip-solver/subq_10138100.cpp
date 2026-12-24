// The enabled solvers propagate along incoming edges. A changed caller
// is scheduled in the top-down work list. Layouts follow initialize.cpp.
#include "cg.h"

struct tagBV;
void FbvSetBit(tagBV *, unsigned long);
class CallGraph {
public:
#pragma pack(push, 1)
    struct EdgeIterator {
        tagCALLGRAPHNODE *node;
        tagCALLGRAPHEDGE *first, *last;
        unsigned char flags;
        EdgeIterator() {}
        EdgeIterator(tagCALLGRAPHNODE *n, unsigned char f) : node(n), first(0), last(0), flags(f) {}
        bool operator==(const EdgeIterator &) const;
        void SetLast();
        void operator++(int) { increment(); SetLast(); }
        tagCALLGRAPHEDGE *Edge() const { return flags & 0x10 ? last : first; }
    private:
        void increment();
    };
#pragma pack(pop)
    unsigned count;
    bool IsValidNode(tagCALLGRAPHNODE *) const;
    EdgeIterator beginRealCallerEdge(tagCALLGRAPHNODE *);
    EdgeIterator endRealCallerEdge(tagCALLGRAPHNODE *n) { return EdgeIterator(n, 1); }
};
// The iterator comparison was folded with the string iterator comparison.
namespace std {
template<class T> struct _Simple_types {};
template<class T> class _String_val {};
template<class Val> class _String_const_iterator {
public:
    void *position;
    bool operator!=(const _String_const_iterator &) const;
};
}
namespace InterProceduralSolver {
class CallGraphPass;
class CallGraphSolver {
public:
    const char *name;
    CallGraphPass *pass;
    char field_c[4];
    unsigned passLimit;
    virtual bool IsEnabled();
    virtual bool InitializeBottomUp(tagCALLGRAPHNODE *, bool);
    virtual bool InitializeTopDown(tagCALLGRAPHNODE *);
    virtual void FinalizeNode(tagCALLGRAPHNODE *);
    virtual bool PropagateToCallee(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool);
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool);
};
struct SolverLink {
    SolverLink *next, *prev;
    CallGraphSolver *value;
};
struct SolverIterator : std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > {
    SolverIterator(SolverLink *link) { position = link; }
    SolverIterator &operator++() { position = ((SolverLink *)position)->next; return *this; }
    CallGraphSolver *operator*() const { return ((SolverLink *)position)->value; }
};
struct SolverList {
    SolverLink *head;
    unsigned size;
    SolverIterator begin() { return SolverIterator(head->next); }
    SolverIterator end() { return SolverIterator(head); }
};
class UniqueCallGraphNodeList {
public:
    tagBV *members;
    unsigned limit;
    __forceinline void Add(tagCALLGRAPHNODE *node) { FbvSetBit(members, node->index); }
};
class CallGraphPass {
    CallGraph *graph;
    UniqueCallGraphNodeList bottomUp, topDown;
    SolverList solvers;
    unsigned calleePasses, callerPasses;
public:
    void PropagateToAllCallers(tagCALLGRAPHNODE *);
};

// @ 0x10138100 open 90% frame: 0x2c instead of 0x30, the loop has two solver-list comparisons and reloads ecx for SetLast
void CallGraphPass::PropagateToAllCallers(tagCALLGRAPHNODE *node)
{
    for (SolverIterator i = solvers.begin(); i != solvers.end(); ++i) {
        CallGraphSolver *solver = *i;
        if (!solver->IsEnabled())
            continue;
        CallGraph::EdgeIterator it = graph->beginRealCallerEdge(node);
        CallGraph::EdgeIterator last = graph->endRealCallerEdge(node);
        if (it == last) {
            if (node->symbol->instantiationFlags & 0x20)
                solver->PropagateToCaller(node, 0, false, false);
            continue;
        }
        while (!(it == last)) {
            unsigned char flags = it.flags;
            tagCALLGRAPHEDGE *edge = it.Edge();
            tagCALLGRAPHNODE *caller = edge->caller;
            if (graph->IsValidNode(caller) &&
                solver->PropagateToCaller(node, edge, (flags & 4) != 0, (flags & 8) != 0))
                topDown.Add(caller);
            it++;
        }
    }
}
}
