// Building and removing dependence edges in the scheduling DAG.
// build: ltcg
#include "dagnode.h"
struct tagDAGEDGE;

tagDAGEDGE *__fastcall DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node);
tagDAGEDGE *__fastcall DagMakeDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

// Add a dependence if it is not already there, merging the modes when it is.
// @ 0x100e4dc0 forced 0,2,3,1; frame align pad
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode)
{
    tagDAGEDGE *e = DagBackwardDep(on, node);
    if (e) {
        e->mode |= mode;
        return e;
    }
    return DagMakeDep(on, node, mode);
}

// The edge of `node` that comes from `on`, if there is one.
tagDAGEDGE *__fastcall DagBackwardDep(tagDAGNODE *on, tagDAGNODE *node)
{
    tagDAGEDGE *e;
    for (e = node->predecessors; e; e = e->nextPred) {
        if (e->from == on)
            break;
    }
    return e;
}
