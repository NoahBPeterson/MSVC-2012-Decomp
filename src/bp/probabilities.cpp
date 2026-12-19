// Block-probability entry points of the pogo pass.
// build: /Oy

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
extern __declspec(thread) int tls_1073c;   // profile state: 2 means the pogo path

// Walks the flowgraph once, handing every block to BpBlockProbabilities.
// @ 0x100829e0 open 64% frame: the original has the double-aligned frame (push ebp / mov ebp, esp / and esp, -8 /
// push ecx) and the build has no frame; no source gave the alignment in a one-file compile. Same cause as
// LgoEvaluateZero 0x1006d150
void __fastcall BpComputeFlowgraphStaticProbabilities(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        BpBlockProbabilities(block);
}

// Chooses the pogo or the static probability computation from the profile state.
// @ 0x100829a0 open 68% schedule: the build pops esi in the shared block right after its last use; the original
// keeps esi live into both exit blocks and pops it before each tail jump (56 against 54 bytes)
void __fastcall BpComputeFlowgraphProbabilities(tagFUNC *func)
{
    FgFindDominatorsGraph(func->graph);
    PogoFindPostDominators(func);
    if (tls_1073c != 2)
        BpComputeFlowgraphStaticProbabilities(func);
    else
        BpComputeFlowgraphPogoProbabilities(func);
}
