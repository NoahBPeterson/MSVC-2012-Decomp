#pragma once
#include "callgraph_solver.h"
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
template<int Pool, class T> class UTCPoolAllocator {};
template<int Pool, class T> T *Allocate();
enum tagMEMPOOL { DeadCatchPool = 5, SolverPool = 43, ExceptionPool = 44, RestrictPool = 45 };
void freemem(tagMEMPOOL);
struct tagBV;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
class CallGraph {
public:
    unsigned count;
    bool IsValidNode(tagCALLGRAPHNODE *) const;
};

namespace std {
template<class T> struct _List_simple_types;
template<class T> class _List_val;
template<class T> class _List_const_iterator {
public:
    void *position;
    bool operator!=(const _List_const_iterator &) const;
};
template<class T> class _List_iterator { void *position; };
template<class T, class A> struct _List_base_types;
template<int, class Base> class _List_alloc;
template<class T, class A> class _List_alloc<0, _List_base_types<T, A> > {
public:
    struct Link { Link *next, *prev; T value; };
    Link *head;
    unsigned size;
    _List_alloc(const A &);
};
template<class T, class A> class list : private A, public _List_alloc<0, _List_base_types<T, A> > {
    typedef _List_val<_List_simple_types<T> > Values;
public:
    typedef _List_const_iterator<Values> Iterator;
    list() : _List_alloc<0, _List_base_types<T, A> >(static_cast<const A &>(*this)) {}
    _List_iterator<Values> erase(Iterator);
};
}

namespace InterProceduralSolver {
class CallGraphPass {
public:
    CallGraph *graph;
    struct WorkList {               // the functions still to visit, by number
        tagBV *bits;
        unsigned size;
        WorkList(unsigned);
    } topDown, bottomUp;
    typedef std::list<CallGraphSolver *, UTCPoolAllocator<43, CallGraphSolver *> > Solvers;
    Solvers solvers;
    CallGraphPass(CallGraph *);
    bool RegisterCallGraphSolver(CallGraphSolver *);
    bool UnRegisterCallGraphSolver(CallGraphSolver *);
    void Initialize();
    void Run();
    void Finalize();
};
extern AccessControlled<CallGraphPass *, ValidateNoWorkerWrite> GlobalCallGraphPass;
}
