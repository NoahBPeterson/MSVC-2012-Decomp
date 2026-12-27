#include "context.h"
struct tagFUNC;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

void __fastcall Peeps(tagFUNC *);
void __fastcall FgBuildFlowGraph(tagFUNC *, int);
void __fastcall LayoutSetPogoLiveData(tagFUNC *);
void __fastcall FgLoopRecog(tagFUNC *, int);
void __fastcall MscRemoveAcyclicScopeEntryKills(tagFUNC *);

// @ 0x10081d70 forced 0,2,4,8,10,3/1,5,6,7,9; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void __fastcall dop2_PostLowerPreRegAllocGlobalOpts(tagFUNC *func)
{
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    Peeps(func);
    tlsContext.line = 0;

    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    FgBuildFlowGraph(func, 0);
    tlsContext.line = 0;

    if (PogoMasterFlag.value == 2) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        LayoutSetPogoLiveData(func);
        tlsContext.line = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    FgLoopRecog(func, 1);
    MscRemoveAcyclicScopeEntryKills(func);
    tlsContext.line = 0;
}
