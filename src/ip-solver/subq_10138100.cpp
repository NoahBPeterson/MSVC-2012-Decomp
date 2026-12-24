// build: ltcg /Ob1
// Lets every enabled solver propagate from a call graph node to its callers (ip-solver.obj).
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
    EdgeIterator beginRealCallerEdge(tagCALLGRAPHNODE *);
    EdgeIterator endRealCallerEdge(tagCALLGRAPHNODE *);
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
// that begin does not read, keeps the iterator in ecx from increment to SetLast (increment is shorter here than
// the real one in cg.obj), and knows that IsValidNode changes no iterator.
__declspec(noinline) CallGraph::EdgeIterator CallGraph::beginRealCallerEdge(tagCALLGRAPHNODE *node)
{
    EdgeIterator it;
    it.first = node->callers;
    it.node = node;
    it.flags = 1;
    it.Advance();
    if (!it.IsNull())
        it.flags |= 4;
    it.SetLast();
    return it;
}

__forceinline CallGraph::EdgeIterator CallGraph::endRealCallerEdge(tagCALLGRAPHNODE *node)
{
    return EdgeIterator(node, 1);
}

__declspec(noinline) bool CallGraph::IsValidNode(tagCALLGRAPHNODE *node) const
{
    return node->index > 0 && node->index < count + 1;
}

__declspec(noinline) void CallGraph::EdgeIterator::increment()
{
    flags &= ~0x10;
    first = first->nextCaller;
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
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, int, int);
};
// The assertion keeps the byte value apart from the argument it is widened to.
static __forceinline bool isFirst(unsigned char f) { bool r = (f & 4) != 0; __assume(r <= 1); return r; }
static __forceinline bool isLast(unsigned char f) { bool r = (f & 8) != 0; __assume(r <= 1); return r; }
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
    void PropagateToAllCallers(tagCALLGRAPHNODE *);
};

// @ 0x10138100 forced counts entry=1000 bi@13.0=0:0:0 bi@53.0=0:0:0 fill; speed off; reg this eax; reg i esi; reg solver edi; reg t280 esi; order 1 5 < 2; order 3 7 < 6
void CallGraphPass::PropagateToAllCallers(tagCALLGRAPHNODE *node)
{
    for (SolverLink *i = solvers.head->next; SolverIterator(i) != solvers.end(); i = i->next) {
        CallGraphSolver *solver = i->value;
        if (!solver->IsEnabled())
            continue;
        CallGraph::EdgeIterator it = graph->beginRealCallerEdge(node);
        CallGraph::EdgeIterator last = graph->endRealCallerEdge(node);
        if (it == last) {
            if (node->sym->flags & 0x20)
                solver->PropagateToCaller(node, 0, false, false);
            continue;
        }
        while (!(it == last)) {
            unsigned char flags = it.flags;
            tagCALLGRAPHEDGE *edge = it.Edge();
            tagCALLGRAPHNODE *caller = edge->caller;
            if (graph->IsValidNode(caller) && solver->PropagateToCaller(node, edge, isFirst(flags), isLast(flags)))
                topDown.Add(caller);
            it++;
        }
    }
}
}
