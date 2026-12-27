// build: ltcg /Ob1
#include "ip-restrict.h"
#include <new>

class CallGraph;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
char *getmem(unsigned, unsigned);
template<int Pool, class T, class A> T *Allocate(A &&arg)
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T(arg.value) : 0;
}

template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T> struct _List_simple_types;
template<class Types> class _List_val;
struct _Iterator_base0;
template<class T, class B> class _List_unchecked_const_iterator {
public:
    void *node;
};
template<class T, class A> class list {
    typedef _List_unchecked_const_iterator<_List_val<_List_simple_types<T> >, _Iterator_base0> Iterator;
    Iterator end;
    unsigned count;
public:
    template<class U> void _Insert(Iterator, U &&);
    __forceinline void push_back(const T &item) { _Insert(end, item); }
};
}

namespace InterProceduralSolver {
class CallGraphPass {
    char field_0[0x14];
    std::list<CallGraphSolver *, UTCPoolAllocator<43, CallGraphSolver *> > solvers;
    char field_1c[8];
public:
    CallGraphPass(CallGraph *);
    bool RegisterCallGraphSolver(CallGraphSolver *);
};
extern AccessControlled<CallGraphPass *, ValidateNoWorkerWrite> GlobalCallGraphPass;

// @ 0x10136410 forced frame align pad
void RunAfterBottomUpPassInitialize()
{
    if (CallGraphInstance.value)
        GlobalCallGraphPass.value = Allocate<43, CallGraphPass>(CallGraphInstance);
}

// @ 0x10137590 forced 0,1,3,2; frame align pad
bool CallGraphPass::RegisterCallGraphSolver(CallGraphSolver *solver)
{
    if (solver->passLimit > 0) {
        CallGraphSolver *registered = solver;
        solvers.push_back(solver);
        registered->pass = this;
    } else {
        return false;
    }
    return true;
}
}
