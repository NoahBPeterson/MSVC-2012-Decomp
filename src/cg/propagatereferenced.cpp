#include "callgraphnode.h"
#include "callgraphedge.h"
struct tagCALLGRAPHNODE;

// Marks every function that can be called from this one. 1 when something new was marked.
// @ 0x10196030 forced 0,4,1,3,5,2
int CgPropagateReferenced(tagCALLGRAPHNODE *node)
{
    int changed = 0;
    for (tagCALLGRAPHEDGE *e = node->callees; e; e = e->nextCallee) {
        tagCALLGRAPHNODE *callee = e->callee;
        if (!callee->referenced) {
            changed = 1;
            callee->referenced = 1;
            CgPropagateReferenced(callee);
        }
    }
    return changed;
}
