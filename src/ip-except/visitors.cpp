// build: ltcg /Ob1 /EHs-c- /GR-
#include "callgraph_pass.h"
#include "exception_solver.h"
struct tagBV {
    void *head;
    char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void FbvSetBit(tagBV *, unsigned long);

namespace InterProceduralExceptionOptimization { class CppEHRegionNode; }
struct ExceptionSummary {
    char field_0[0x10];
    InterProceduralExceptionOptimization::CppEHRegionNode *root;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x8c];
    unsigned long index : 31;
    char field_90[6];
    ExceptionSummary *summary;
    char field_9a[12];
    tagBV *deadCatches;
};
#pragma pack(pop)
struct tagCALLGRAPHEDGE {
    char field_0[12];
    tagCALLGRAPHNODE *node;
};

namespace InterProceduralExceptionOptimization {
class CppEHRegionNode {
public:
    CppEHRegionNode *next, *firstCatch;
    char field_8[8];
    CppEHRegionNode *nextCatch;
    char field_14[0x20];
    unsigned char flags;
    tagBV *GetInFlightThrowInfoSymbols();
    bool GetHasUnknownInFlightThrownTypes();
    bool Calls(tagCALLGRAPHNODE *);
    bool UpdateInFlightThrowInfoSymbols(tagBV *);
    bool SetHasUnknownInFlightThrownTypes();
    void PostOrderTraversal(CppEHRegionNodeVisitorBase *);
    void SetIsDead(bool);
};

// The linked specialization always clears the dead bit.
void CppEHRegionNode::SetIsDead(bool)
{
    flags &= 0x7f;
}

// @ 0x10138aa0 forced frame align pad
CollectDeadCatchesVisitor::CollectDeadCatchesVisitor(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = (char)pool;
    deadCatches = bv;
}

// @ 0x10139fa0 forced 0,5/1,2,3,4
void CollectDeadCatchesVisitor::VisitTry(CppEHRegionNode *node)
{
    if ((node->flags & 0x20) && !node->GetInFlightThrowInfoSymbols()) {
        for (CppEHRegionNode *handler = node->firstCatch; handler; handler = handler->nextCatch)
            handler->SetIsDead(false);
    }
}

// @ 0x1013be70 forced frame align pad
PropagateThrownTypesVisitor::PropagateThrownTypesVisitor(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = (char)pool;
    types = bv;
    bv = BvAllocPbv(pool);
    bv->pool = (char)pool;
    previous = bv;
    changed = requeue = 0;
    field_c_1 = 1;
}

// @ 0x10138ad0 forced 0,1,2,3,10,11,4,5,6,7,8,9; spill unknown; reg types ebx
void PropagateInFlightThrownTypesVisitor::VisitNodeHelper(CppEHRegionNode *region)
{
    tagBV *types = region->GetInFlightThrowInfoSymbols();
    bool unknown = region->GetHasUnknownInFlightThrownTypes();
    if (!types && !unknown)
        return;
    tagCALLGRAPHNODE *target = node;
    if (target && region->Calls(target)) {
        CppEHRegionNode *root = target->summary->root;
        if (types && root->UpdateInFlightThrowInfoSymbols(types))
            changed = 1;
        if (unknown && root->SetHasUnknownInFlightThrownTypes())
            changed = 1;
    }
}

// @ 0x1013be30 exact
ThrownExceptionSolver::ThrownExceptionSolver()
    : CallGraphSolver("ThrowExceptionSolver"), thrown(ExceptionPool)
{
    enabled = true;
    passLimit = 42;
}

// Nothing comes from the callers. The linker keeps one copy of this and of RestrictSolver::InitializeTopDown.
bool ThrownExceptionSolver::InitializeTopDown(tagCALLGRAPHNODE *, bool)
{
    return false;
}

// What a visitor does at a region it has no function for: nothing. The linker keeps one empty function with these
// parameters, enop_ul_psym_us.
void CppEHRegionNodeVisitorBase::VisitRoot(CppEHRegionNode *) {}
void CppEHRegionNodeVisitorBase::VisitTry(CppEHRegionNode *) {}
void CppEHRegionNodeVisitorBase::VisitCatch(CppEHRegionNode *) {}
void CppEHRegionNodeVisitorBase::VisitDefault(CppEHRegionNode *) {}
void CppEHRegionNodeVisitorBase::BeginVisitChildren(CppEHRegionNode *) {}
void CppEHRegionNodeVisitorBase::EndVisitChildren(CppEHRegionNode *) {}
void DeleteDeadCatchesVisitor::VisitTry(CppEHRegionNode *) {}

// @ 0x10138780 exact
void ThrownExceptionSolver::FinalizeNode(tagCALLGRAPHNODE *node)
{
    CppEHRegionNode *root = node->summary->root;
    if (root) {
        // The aligned visitor makes the compiler realign esp and address both fields through it.
        __declspec(align(8)) CollectDeadCatchesVisitor visitor(DeadCatchPool);
        root->PostOrderTraversal(&visitor);
        node->deadCatches = visitor.deadCatches->head ? visitor.deadCatches : 0;
    }
}

// @ 0x10138260 forced 0,1,2,4,6,3,5
bool ThrownExceptionSolver::PropagateToCaller(tagCALLGRAPHNODE *node, tagCALLGRAPHEDGE *edge, bool revisit, bool)
{
    bool changed = false;
    CppEHRegionNode *root = node->summary->root;
    if (root) {
        if (revisit || !edge) {
            thrown.Reset();
            root->PostOrderTraversal(&thrown);
        }
        changed = thrown.changed;
        if (thrown.requeue)
            FbvSetBit(pass->topDown.bits, node->index);
    }
    return changed;
}

// @ 0x10137be0 forced 0,1,2,3,6,4,5
bool ThrownExceptionSolver::PropagateToCallee(tagCALLGRAPHNODE *node, tagCALLGRAPHEDGE *edge, bool, bool)
{
    bool changed = false;
    tagCALLGRAPHNODE *target = 0;
    if (edge)
        target = edge->node;
    CppEHRegionNode *root = node->summary->root;
    if (root) {
        inFlight.Reset(target);
        root->PostOrderTraversal(&inFlight);
        changed = inFlight.changed;
        if (changed && target)
            FbvSetBit(pass->bottomUp.bits, target->index);
    }
    return changed;
}
}
