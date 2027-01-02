#include "accesscontrolled.h"
class CallGraph;
struct tagCALLGRAPHNODE;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

namespace InterProceduralCrossPointer {
// @ 0x101354e0 exact
bool IsEnabled()
{
    if (!PogoMasterFlag.value && CGnodes.value && CallGraphInstance.value)
        return bool(Ltcg.value);
    return false;
}
}
