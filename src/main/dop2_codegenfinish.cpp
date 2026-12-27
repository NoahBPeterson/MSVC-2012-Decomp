// Finishes code generation of a function: final lowering, then the late global optimisations when they are on.
#include "context.h"
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(int);
// The start of a back-end pass: stop if the build is being aborted.
static __forceinline void BeginPass()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
}
struct tagFUNC { char field_0[0xe4]; unsigned flags, flags2; };
struct tagMOD { char field_0[0x394]; unsigned flags_394; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
void FgBuildFlowGraph(tagFUNC *, int);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
void LoFinalLower(tagFUNC *);
void FgThreadDFOAndFreeDeadCode(tagFUNC *);
void LateGlobalOptimize(tagFUNC *, int, int, int);
void FgFreeExistingGraph(tagFUNC *);
void MdmEarlyExits(tagFUNC *);
void MdmAvoidRetypeFaults(tagFUNC *);
// @ 0x10091c90 forced 0,2,5,16,21,6,7,9,10,12,13,15,11,14/1,3,4,8,17,18,19,20; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?LateGlobalOptimize@@YIXPAUtagFUNC@@HHH@Z dead=1,2,3
void dop2_CodegenFinish(tagFUNC *func)
{
    BeginPass();
    if (tlsContext.profileMode == 2 && tlsContext.tls_10758)
        FgBuildFlowGraph(func, 0);
    LoFinalLower(func);
    tlsContext.line = 0;
    if (tlsContext.optimizing && !FWvmSafe.value) {
        BeginPass();
        FgBuildFlowGraph(func, 0);
        FgThreadDFOAndFreeDeadCode(func);
        LateGlobalOptimize(func, 0, 0, 0);
        FgFreeExistingGraph(func);
        tlsContext.line = 0;
        if (!(tlsContext.module->flags_394 & 0x4000000)) {
            BeginPass();
            MdmEarlyExits(func);
            tlsContext.line = 0;
        }
        BeginPass();
        MdmAvoidRetypeFaults(func);
        tlsContext.line = 0;
    }
    tlsContext.inlining = 0;
    if (tlsContext.profileMode == 2 && tlsContext.tls_10758) {
        BeginPass();
        FgBuildFlowGraphMinimal(func, false);
        FgFreeExistingGraph(func);
        tlsContext.line = 0;
    }
}
