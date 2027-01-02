// build: ltcg
// globdf.obj: initialising a function's data-flow graph.
#include "globdf.h"

void __fastcall GdfInitFlowGraphNode(tagBLOCK *block, int phase);

// @ 0x1009cb50 forced frame align pad
void GdfInitFlowGraph(tagFUNC *func, int phase)
{
    GdfFlowNode *node = (GdfFlowNode *)func->graph;
    freemem(MEMPOOL_GLOBAL);
    while (node = node->next)
        GdfInitFlowGraphNode((tagBLOCK *)node, phase);
}
