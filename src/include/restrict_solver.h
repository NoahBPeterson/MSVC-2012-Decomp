#pragma once
#include "callgraph_solver.h"

namespace InterProceduralRestrictAnalysis {
// Which pointers stay `restrict` over the whole program (ip-restrict.obj).
class RestrictSolver : public InterProceduralSolver::CallGraphSolver {
    bool changed;
public:
    RestrictSolver() : CallGraphSolver("RestrictSolver")
    {
        passLimit = 100;
        enabled = true;
    }
    virtual bool InitializeTopDown(tagCALLGRAPHNODE *, bool);
    virtual bool InitializeBottomUp(tagCALLGRAPHNODE *);
    virtual void FinalizeNode(tagCALLGRAPHNODE *);
    virtual bool PropagateToCallee(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool);
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool);
};
}
