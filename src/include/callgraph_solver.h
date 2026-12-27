#pragma once

struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;

namespace InterProceduralSolver {
class CallGraphPass;

// One analysis over the call graph. CallGraphPass asks each registered one about every function, first from the callers
// down, then from the callees up, and again for as long as something is propagated. The order of the functions is that
// of the solvers' tables in the DLL.
class CallGraphSolver {
public:
    const char *name;
    CallGraphPass *pass;
    bool enabled;
    unsigned passLimit;                 // how often a function may be visited

    CallGraphSolver(const char *solver) : name(solver) {}
    virtual bool IsEnabled();
    virtual bool InitializeTopDown(tagCALLGRAPHNODE *, bool) = 0;
    virtual bool InitializeBottomUp(tagCALLGRAPHNODE *) = 0;
    virtual void FinalizeNode(tagCALLGRAPHNODE *) = 0;
    virtual bool PropagateToCallee(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool) = 0;
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool) = 0;
};
}
