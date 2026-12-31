#include "func.h"
struct tagGRAPH;
struct tagFLOWGRAPH;
void FgNaturalLoopRecog(tagFUNC *func);
void WrnFixExitGotoArcs(tagFUNC *func);
int FuncHasScopeExitFlow(tagFUNC *func);
void FgNumberBlocksDFO(tagFUNC *func);
int FgFixScopeGotoFlow(tagFUNC *func);
void GrInitDFOWalk(tagGRAPH *graph);
void FgFindDominatorsGraph(tagFLOWGRAPH *graph);

// Finds loops, numbers the blocks and repairs jumps out of scopes before the warnings are computed.
// @ 0x101085e0 forced 0,2,1
void WrnPrepareFlowGraph(tagFUNC *func)
{
    FgNaturalLoopRecog(func);
    WrnFixExitGotoArcs(func);
    if (FuncHasScopeExitFlow(func)) {
        FgFixScopeGotoFlow(func);
        GrInitDFOWalk((tagGRAPH *)func->graph);
        FgNumberBlocksDFO(func);
        FgFindDominatorsGraph(func->graph);
    } else {
        FgNumberBlocksDFO(func);
    }
}
