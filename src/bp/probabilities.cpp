// Block-probability entry points of the pogo pass.
// build: /Oy
#include "context.h"

struct tagBLOCK;
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagBLOCK {
    tagBLOCK *next;        // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;   // 0x08
};

void __fastcall BpBlockProbabilities(tagBLOCK *block);
void __fastcall BpComputeFlowgraphPogoProbabilities(tagFUNC *func);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *graph);
void __fastcall PogoFindPostDominators(tagFUNC *func);

// Walks the flowgraph once, handing every block to BpBlockProbabilities.
// @ 0x100829e0 forced frame align on
void __fastcall BpComputeFlowgraphStaticProbabilities(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        BpBlockProbabilities(block);
}

// Chooses the pogo or the static probability computation from the profile state.
// @ 0x100829a0 forced frame align pad
// keeps esi live into both exit blocks and pops it before each tail jump (56 against 54 bytes)
void __fastcall BpComputeFlowgraphProbabilities(tagFUNC *func)
{
    FgFindDominatorsGraph(func->graph);
    PogoFindPostDominators(func);
    if (tlsContext.profileMode != 2)
        BpComputeFlowgraphStaticProbabilities(func);
    else
        BpComputeFlowgraphPogoProbabilities(func);
}
