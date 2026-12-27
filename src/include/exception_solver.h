#pragma once
#include "callgraph_solver.h"

// Which exceptions each function lets out, over the whole call graph (ip-except.obj), and the walks over a function's
// exception regions that it is made of.
struct tagBV;
enum tagMEMPOOL;

namespace InterProceduralExceptionOptimization {
class CppEHRegionNode;

// What CppEHRegionNode::PostOrderTraversal calls at each region: before and after the regions inside it, then the
// function for its kind. Here they do nothing.
class CppEHRegionNodeVisitorBase {
public:
    virtual void VisitRoot(CppEHRegionNode *);
    virtual void VisitTry(CppEHRegionNode *);
    virtual void VisitCatch(CppEHRegionNode *);
    virtual void VisitDefault(CppEHRegionNode *);
    virtual void BeginVisitChildren(CppEHRegionNode *);
    virtual void EndVisitChildren(CppEHRegionNode *);
};

// From the callees up: the types that a region throws.
class PropagateThrownTypesVisitor : public CppEHRegionNodeVisitorBase {
public:
    tagBV *types, *previous;
    unsigned char changed : 1;
    unsigned char field_c_1 : 1;
    unsigned char requeue : 1;
    PropagateThrownTypesVisitor(tagMEMPOOL);
    void Reset() { changed = requeue = 0; }
    virtual void VisitRoot(CppEHRegionNode *);
    virtual void VisitTry(CppEHRegionNode *);
    virtual void VisitCatch(CppEHRegionNode *);
    void VisitNodeHelperWithChange(CppEHRegionNode *);
    bool VisitNodeHelper(CppEHRegionNode *);
};

// From the callers down: the types in flight where a function is called.
class PropagateInFlightThrownTypesVisitor : public CppEHRegionNodeVisitorBase {
public:
    tagCALLGRAPHNODE *node;
    unsigned char changed : 1;
    PropagateInFlightThrownTypesVisitor() : node(0) {}
    void Reset(tagCALLGRAPHNODE *target) { changed = 0; node = target; }
    virtual void VisitRoot(CppEHRegionNode *);
    virtual void VisitTry(CppEHRegionNode *);
    virtual void VisitCatch(CppEHRegionNode *);
    void VisitNodeHelper(CppEHRegionNode *);
};

// The handlers that nothing reaches, by the number of their region.
class CollectDeadCatchesVisitor : public CppEHRegionNodeVisitorBase {
public:
    tagBV *deadCatches;
    CollectDeadCatchesVisitor(tagMEMPOOL);
    virtual void VisitTry(CppEHRegionNode *);
    virtual void VisitCatch(CppEHRegionNode *);
};

class DeleteDeadCatchesVisitor : public CppEHRegionNodeVisitorBase {
    tagBV *deadCatches;
public:
    __forceinline DeleteDeadCatchesVisitor(tagBV *dead) : deadCatches(dead) {}
    virtual void VisitTry(CppEHRegionNode *);
    virtual void VisitCatch(CppEHRegionNode *);
};

class ThrownExceptionSolver : public InterProceduralSolver::CallGraphSolver {
    PropagateThrownTypesVisitor thrown;
    PropagateInFlightThrownTypesVisitor inFlight;
public:
    ThrownExceptionSolver();
    virtual bool InitializeTopDown(tagCALLGRAPHNODE *, bool);
    virtual bool InitializeBottomUp(tagCALLGRAPHNODE *);
    virtual void FinalizeNode(tagCALLGRAPHNODE *);
    virtual bool PropagateToCallee(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool);
    virtual bool PropagateToCaller(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool);
};
}
