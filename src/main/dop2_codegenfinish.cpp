// Finishes code generation of a function: final lowering, then the late global optimisations when they are on.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(int);
struct ThreadState {
    char field_8[0x848];
    struct tagMOD * module;
    char field_854[0xd468];
    int pass;
    char field_dcc0[0x34];
    int globalOpt;
    char field_dcf8[0x30];
    int field_dd28;
    char field_dd2c[0x2a10];
    int pogo;
    char field_10740[0x18];
    int field_10758;
};
extern __declspec(thread) ThreadState tls_8;
// The start of a back-end pass: stop if the build is being aborted.
static __forceinline void BeginPass()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tls_8.pass = 0;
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
    if (tls_8.pogo == 2 && tls_8.field_10758)
        FgBuildFlowGraph(func, 0);
    LoFinalLower(func);
    tls_8.pass = 0;
    if (tls_8.globalOpt && !FWvmSafe.value) {
        BeginPass();
        FgBuildFlowGraph(func, 0);
        FgThreadDFOAndFreeDeadCode(func);
        LateGlobalOptimize(func, 0, 0, 0);
        FgFreeExistingGraph(func);
        tls_8.pass = 0;
        if (!(tls_8.module->flags_394 & 0x4000000)) {
            BeginPass();
            MdmEarlyExits(func);
            tls_8.pass = 0;
        }
        BeginPass();
        MdmAvoidRetypeFaults(func);
        tls_8.pass = 0;
    }
    tls_8.field_dd28 = 0;
    if (tls_8.pogo == 2 && tls_8.field_10758) {
        BeginPass();
        FgBuildFlowGraphMinimal(func, false);
        FgFreeExistingGraph(func);
        tls_8.pass = 0;
    }
}
