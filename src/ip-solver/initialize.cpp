// Empties both work lists and asks every enabled solver which call graph nodes to start from.
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct tagBV;
void FbvSetBit(tagBV *, unsigned long);
void FbvZeroAll(tagBV *);
struct tagCALLGRAPHEDGE;
struct tagCALLEE {
    char field_0[0x5c];
    unsigned char flags;
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagCALLEE *sym;
    char field_8[0x84];
    unsigned index : 31;
    unsigned : 1;
    char field_90[0x23];
    unsigned char flags;
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *nextCallee, *nextCaller;
    tagCALLGRAPHNODE *caller, *callee;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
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
        bool operator!=(const EdgeIterator &) const;
        void SetLast();
        void operator++(int) { increment(); SetLast(); }
        tagCALLGRAPHEDGE *Edge() const { return flags & 0x10 ? last : first; }
    private:
        void increment();
    };
#pragma pack(pop)
    unsigned count;
    bool IsValidNode(tagCALLGRAPHNODE *) const;
    EdgeIterator endRealCallerEdge(tagCALLGRAPHNODE *n) { return EdgeIterator(n, 1); }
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
    SolverIterator begin() { return SolverIterator((*(SolverLink *volatile *)&head)->next); }
    SolverIterator end() { return SolverIterator(head); }
};
class UniqueCallGraphNodeList {
public:
    tagBV *members;
    unsigned limit;
    struct iterator {
        UniqueCallGraphNodeList *list;
        unsigned index;
        iterator(UniqueCallGraphNodeList *owner, unsigned position) : list(owner), index(position) {}
        bool operator!=(const iterator &other) const;
        void operator++(int);
        void operator--(int);
        tagCALLGRAPHNODE *pop();
    };
    iterator begin();
    iterator end() { return iterator(this, limit); }
    iterator rend() { return iterator(this, 0); }
    __forceinline void Clear() { FbvZeroAll(members); }
    __forceinline void Add(tagCALLGRAPHNODE *node) { FbvSetBit(members, node->index); }
};
class CallGraphPass {
    CallGraph *graph;
    UniqueCallGraphNodeList bottomUp, topDown;
    SolverList solvers;
    unsigned calleePasses, callerPasses;
public:
    bool IsEntryPoint(tagCALLGRAPHNODE *) const;
    void Initialize();
};
// @ 0x10138050 forced 0,1,2,3,4,10,11,12,13,5,6,8,9/7
void CallGraphPass::Initialize()
{
    bottomUp.Clear();
    topDown.Clear();
    calleePasses = 0;
    callerPasses = 0;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (graph->IsValidNode(node) && !(node->flags & 8)) {
            bool entry = IsEntryPoint(node);
            for (SolverIterator i = solvers.begin(); i.position != solvers.end().position; ++i) {
                CallGraphSolver *solver = *i;
                if (!solver->IsEnabled())
                    continue;
                if (solver->InitializeBottomUp(node, entry))
                    bottomUp.Add(node);
                if (solver->InitializeTopDown(node))
                    topDown.Add(node);
            }
        }
    }
}
}
