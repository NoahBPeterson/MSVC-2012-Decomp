// Volatile dependence edges in the scheduler's DAG.
#include "context.h"
struct tagDAGNODE;

struct tagDAGEDGE;
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

void __fastcall DagMakeVolatileDep(tagDAGNODE *node);

// @ 0x100e5400 forced 0,2,1; frame align pad
void __fastcall DagMakeVolatileDep(tagDAGNODE *node)
{
    tagDAGNODE *last = tlsContext.lastVolatile;
    if (last)
        DagMakeOrUpdateDep(last, node, 0x2000);
    tlsContext.lastVolatile = node;
}
