// Runs the late flow-graph optimisations of a function.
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
enum FG_MERGE_ENUM { FG_MERGE_2 = 2 };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
void FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
void PogoOptAnnotationDirectedCodeMotion(tagFUNC *);
void PogoOptCodeMotion(tagFUNC *);
void FgCodeMotion(tagFUNC *);
int MdmOptimizeProlog(tagFUNC *);
void FgCoalesceLabels(tagFUNC *);
void FgRemoveAllDeadCodeAfterBranchOrReturn(tagFUNC *);
// @ 0x100486d0 forced 0,2,6,10,12,13,14,16,17,18,11,15/1,3,4,5,7,8,9
void dop2_FinalFlowOpts(tagFUNC *func)
{
    BeginPass();
    FgDoLateFlowOpts(func, FG_MERGE_2);
    tlsContext.line = 0;
    if (PogoMasterFlag.value == 2) {
        BeginPass();
        PogoOptAnnotationDirectedCodeMotion(func);
        tlsContext.line = 0;
    }
    if (tlsContext.profileMode == 2) {
        BeginPass();
        PogoOptCodeMotion(func);
        tlsContext.line = 0;
    }
    BeginPass();
    if (!(func->flags & 0x4a00000))
        FgCodeMotion(func);
    MdmOptimizeProlog(func);
    tlsContext.line = 0;
    BeginPass();
    if (!(func->flags & 0x4a00000))
        FgCoalesceLabels(func);
    tlsContext.line = 0;
    FgRemoveAllDeadCodeAfterBranchOrReturn(func);
    tlsContext.line = 0;
}
