// build: /EHs-c-
#include "callgraph_pass.h"
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0xaf];
    unsigned char flags;
};

namespace InterProceduralSolver {
inline CallGraphPass::WorkList::WorkList(unsigned n) : bits(FbvCreate(SolverPool, n)), size(n) {}

// @ 0x101b22e0 exact
CallGraphPass::CallGraphPass(CallGraph *cg)
    : topDown(cg->count + 1), bottomUp(cg->count + 1)
{
    graph = cg;
}

// @ 0x101378f0 forced 0,1,5,2,3,4,6,7; counts entry=1000 bi@5.0=0:0:0 fill; speed off
bool CallGraphPass::UnRegisterCallGraphSolver(CallGraphSolver *solver)
{
    Solvers::Link *head = solvers.head;
    Solvers::Link *link = head->next;
    Solvers::Iterator end = { head };
    Solvers::Iterator it = { link };
    while (it != end && link->value != solver) {
        link = link->next;
        it.position = link;
    }
    bool found;
    {
        // A temporary of its own: it shares its stack slot with erase's result.
        Solvers::Iterator sentinel = { head };
        found = it != sentinel;
    }
    if (found) {
        Solvers::Iterator position = { link };
        solvers.erase(position);
        solver->pass = 0;
        return true;
    }
    return false;
}

// The linker keeps one copy of this and of Tuple::get_kind.
bool CallGraphSolver::IsEnabled()
{
    return enabled;
}

// @ 0x10137ff0 forced 0,1,2,6,7,8,3,4,5,9,10; counts entry=1000 bi@17.0=0:0:0 fill; speed off; reg node edi; reg link esi
void CallGraphPass::Finalize()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (graph->IsValidNode(node) && !(node->flags & 8)) {
            Solvers::Link *link = solvers.head;
            while ((link = link->next) != solvers.head) {
                CallGraphSolver *solver = link->value;
                if (solver->IsEnabled())
                    solver->FinalizeNode(node);
            }
        }
    }
}
}
