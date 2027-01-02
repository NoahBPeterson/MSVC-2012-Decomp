// Depth-first ordering of a function's flow graph before loop recognition.
#include "fleet/flowblocks_t192.h"
#include "accesscontrolled.h"

void __fastcall FgThreadDFOAndFreeDeadCode(tagFUNC *);
void __fastcall FgChangeNextToDFOEx(tagFUNC *, int);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
enum LG_OPTIONS { NoOptions = 0, AllOptions = -1 };
void __fastcall LgBuildLoopGraph(tagFUNC *, LG_OPTIONS);
void __fastcall PogoFgRemoveDummyFlow(tagFUNC *);

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// @ 0x10107f20 forced 0,1,3/2; frame align pad; reg func esi; reg flag edi
void __fastcall FgDFOReorderLoopRecogEx(tagFUNC *func, int flag, int mode)
{
    FgThreadDFOAndFreeDeadCode(func);
    FgChangeNextToDFOEx(func, mode);
    if (flag && PogoMasterFlag.value == 2)
        PogoFgRemoveDummyFlow(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgFindDominatorsGraph(func->graph);
    LgBuildLoopGraph(func, flag ? AllOptions : NoOptions);
}
