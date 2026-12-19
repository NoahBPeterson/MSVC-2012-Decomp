// ip-solver.obj: the one call-graph pass, made from its pool.
// build: ltcg /Ob1
#include <new>

class CallGraph;
class ValidateNoWorkerWrite;

namespace InterProceduralSolver {
class CallGraphPass {
    char field_0[0x24];               // the solvers registered with the pass, and its lists
public:
    CallGraphPass(CallGraph *) throw();
};
}

// Something only the main thread may write: a guarded pointer.
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
extern AccessControlled<InterProceduralSolver::CallGraphPass *, ValidateNoWorkerWrite> GlobalCallGraphPass;
char *getmem(unsigned, unsigned);

// One object of the class, from the pool; nothing when the pool is empty.
template<int Pool, class T, class A> T *Allocate(A &&arg)
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T(arg.value) : 0;
}
// @ 0x10136430 open 75% frame: the original keeps a 4-byte slot it never uses (push ecx on entry, pop ecx at each
// return): the place where the unspecialized form saves esi for its argument (0x101b2330), left empty once the
// argument became the global. This build has no slot
template InterProceduralSolver::CallGraphPass *Allocate<43, InterProceduralSolver::CallGraphPass,
                                                       AccessControlled<CallGraph *, ValidateNoWorkerWrite> &>(
    AccessControlled<CallGraph *, ValidateNoWorkerWrite> &);

// The only caller (its marker is in register.cpp). With it in the file the whole-program link sees that the
// argument is always CallGraphInstance, as it did in the original.
void RunAfterBottomUpPassInitialize()
{
    if (CallGraphInstance.value)
        GlobalCallGraphPass.value = Allocate<43, InterProceduralSolver::CallGraphPass>(CallGraphInstance);
}
