// Building the flow graph of a function from its tuple list.
#include "fleet/flowblocks_t192.h"
#include "context.h"

void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgCoalesceLabels(tagFUNC *);
void __fastcall FgDeleteUnusedLabels(tagFUNC *);
void __fastcall FgBuildBasicBlocks(tagFUNC *);
void __fastcall FgAddAllArcs(tagFUNC *);
void __fastcall FgSortFlow(tagFUNC *);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *);

// @ 0x10108b80 forced 0,2,1; frame align pad
void __fastcall FgBuildFlowGraph(tagFUNC *func, int)
{
    FgFreeExistingGraph(func);
    tlsContext.tls_dc4c = 0;
    FgCoalesceLabels(func);
    FgDeleteUnusedLabels(func);
    FgBuildBasicBlocks(func);
    FgAddAllArcs(func);
    FgSortFlow(func);
    if (tlsContext.profileMode == 2)
        PogoFgAnnotateFlowGraph(func);
}
