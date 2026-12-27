#include "callgraph_pass.h"
#include "exception_solver.h"
namespace InterProceduralExceptionOptimization {
using namespace InterProceduralSolver;
bool IsEnabled();
class CppEHRegionNode {
    CppEHRegionNode *next;
    char field_4[0x10];
    CppEHRegionNode *firstChild;
    char field_18[0x18];
    int field_30 : 8;
    int kind : 4;
public:
    void PostOrderTraversal(CppEHRegionNodeVisitorBase *);
};

// @ 0x101387d0 forced 0,1,2,3,9,10,4,5,7,8,6
void CppEHRegionNode::PostOrderTraversal(CppEHRegionNodeVisitorBase *visitor)
{
    visitor->BeginVisitChildren(this);
    for (CppEHRegionNode *child = firstChild; child; child = child->next)
        child->PostOrderTraversal(visitor);
    visitor->EndVisitChildren(this);
    switch (kind) {
    case 1: visitor->VisitRoot(this); break;
    case 2: visitor->VisitTry(this); break;
    case 3: visitor->VisitCatch(this); break;
    default: visitor->VisitDefault(this); break;
    }
}

// @ 0x1013a890 forced frame align pad
void RunAfterBottomUpPass()
{
    if (IsEnabled()) {
        ThrownExceptionSolver *solver = Allocate<44, ThrownExceptionSolver>();
        GlobalCallGraphPass.value->RegisterCallGraphSolver(solver);
        GlobalCallGraphPass.value->Initialize();
        GlobalCallGraphPass.value->Run();
        GlobalCallGraphPass.value->Finalize();
        GlobalCallGraphPass.value->UnRegisterCallGraphSolver(solver);
        freemem(ExceptionPool);
    }
}
}
