// @ 0x10137c50 forced 0,1,2,7,8,9,10,11,12,18,13,17,4,5,3,6,16,19,14,15; counts entry=1000 bi@13.0=0:0:0 bi@57.0=0:0:0 fill; speed off; reg t255 esi; reg i$1 esi; reg solver$1 edi; reg this$1 eax; slot $T2955 -8; slot $T2956 -16; order 1 5 < 2
// build: ltcg /Ob1
// Lets every enabled solver propagate from a call graph node to its callees (ip-solver.obj).
struct tagBV;
void FbvSetBit(tagBV *, unsigned long);
struct tagCALLGRAPHEDGE;
struct tagCALLEE {
    char field_0[0x5c];
    unsigned char flags;
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagCALLEE *sym;
    int field_8;
    tagCALLGRAPHEDGE *callees, *callers;
    char field_14[0x78];
    unsigned index : 31;
    unsigned : 1;
    char field_90[0x23];
    unsigned char flags;
};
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
        __forceinline EdgeIterator() : node(0), first(0), last(0), flags(0) {}
        void Advance();
        bool IsNull() const;
        __forceinline EdgeIterator(tagCALLGRAPHNODE *n, unsigned char f) : node(n), first(0), last(0), flags(f) {}
        bool operator==(const EdgeIterator &) const;
        bool operator!=(const EdgeIterator &) const;
        void SetLast();
        __forceinline void operator++(int) { increment(); SetLast(); }
        __forceinline tagCALLGRAPHEDGE *Edge() const { return flags & 0x10 ? last : first; }
    private:
        void increment();
    };
#pragma pack(pop)
    unsigned count;
    bool IsValidNode(tagCALLGRAPHNODE *) const;
    EdgeIterator beginRealCalleeEdge(tagCALLGRAPHNODE *);
    EdgeIterator endRealCalleeEdge(tagCALLGRAPHNODE *);
};
namespace std {
template<class T> struct _Simple_types {};
template<class T> class _String_val {};
template<class Val> class _String_const_iterator {
public:
    void *position;
    bool operator!=(const _String_const_iterator &) const;
};
}
// Bodies for the link, which decides from them how the caller below is written: it leaves out the CallGraph pointer
// that begin and end do not read, keeps the iterator in ecx from increment to SetLast (increment is shorter here than
// the real one in cg.obj), and knows that IsValidNode changes no iterator.
__declspec(noinline) CallGraph::EdgeIterator CallGraph::beginRealCalleeEdge(tagCALLGRAPHNODE *node)
{
    EdgeIterator it;
    it.first = node->callees;
    it.node = node;
    it.flags = 2;
    it.Advance();
    if (!it.IsNull())
        it.flags |= 4;
    it.SetLast();
    return it;
}

__declspec(noinline) CallGraph::EdgeIterator CallGraph::endRealCalleeEdge(tagCALLGRAPHNODE *node)
{
    return EdgeIterator(node, 2);
}

__declspec(noinline) bool CallGraph::IsValidNode(tagCALLGRAPHNODE *node) const
{
    return node->index > 0 && node->index < count + 1;
}

__declspec(noinline) void CallGraph::EdgeIterator::increment()
{
    flags &= ~0x10;
    first = first->nextCallee;
}

__declspec(noinline) void CallGraph::EdgeIterator::SetLast()
{
    flags &= ~8;
    if (!first && !last)
        return;
    EdgeIterator next = *this;
    next.increment();
    if (!next.first && !next.last)
        flags |= 8;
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
    __forceinline SolverIterator(SolverLink *link) { position = link; }
};
struct SolverList {
    SolverLink *head;
    unsigned size;
    __forceinline SolverIterator end() { return SolverIterator(head); }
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
    void PropagateToAllCallees(tagCALLGRAPHNODE *);
};

void CallGraphPass::PropagateToAllCallees(tagCALLGRAPHNODE *node)
{
    for (SolverLink *i = solvers.head->next; SolverIterator(i) != solvers.end(); i = i->next) {
        CallGraphSolver *solver = i->value;
        if (!solver->IsEnabled())
            continue;
        CallGraph::EdgeIterator e = graph->beginRealCalleeEdge(node);
        CallGraph::EdgeIterator last = graph->endRealCalleeEdge(node);
        if (e == last) {
            if (node->sym->flags & 0x20)
                solver->PropagateToCallee(node, 0, false, false);
            continue;
        }
        for (; e != last; e++) {
            tagCALLGRAPHEDGE *edge = e.Edge();
            tagCALLGRAPHNODE *callee = edge->callee;
            if (graph->IsValidNode(callee)) {
                bool a = (e.flags >> 2) & 1, b = (e.flags >> 3) & 1;
                if (solver->PropagateToCallee(node, edge, a, b))
                    bottomUp.Add(callee);
            }
        }
    }
}
}
