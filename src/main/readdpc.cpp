// build: /Zc:wchar_t-
// Reads the function of a DPC invocation and runs the front half of the back end over it.
#include "context.h"
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;                            // 0x08
    int field_c[3];
    int field_18;
    char field_1c[0xe4 - 0x1c];
    unsigned field_e4_0 : 24;                       // 0xe4
    unsigned hasCxxEH : 1;
    unsigned field_e4_25 : 4;
    unsigned field_e4_29 : 1;
    unsigned field_e4_30 : 2;
};

void ModStartFunction(tagSYMBOL *symbol);
void startproc(tagSYMBOL *symbol);
extern "C" void __fastcall ExitPass(int code);
__declspec(noreturn) void assert(const unsigned short *file, int line);
tagFUNC *RdrReadProc(tagSYMBOL *symbol);
void MscRVOProcessFunc(tagFUNC *func);
void MscRVOCleanup(tagFUNC *func);
void precanon_CxxEH(tagFUNC *func, int, int);
void CxxEH_canons(tagFUNC *func, int);
void postprocess_CxxEH(tagFUNC *func, int);
void DPPrepareForInlining(tagFUNC *func);
void Inline(tagFUNC *func);
void FgBuildFlowGraphMinimal(tagFUNC *func, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int);
void FgFreeExistingGraph(tagFUNC *func);
void WrnEmitWarnings(tagFUNC *func);
void MscFixGotoLinenumber(tagFUNC *func);
void DPProcessStubBufferInfoAndContextErrorCheck(tagFUNC *func);
void FgSimpleFoldCmps(tagFUNC *func);
void FgBuildFlowGraph(tagFUNC *func, int);
void ItfBuildInterference(tagFUNC *func);
void FgDFOReorderLoopRecogEx(tagFUNC *func, int, int);
void MscRemoveAcyclicScopeEntryKills(tagFUNC *func);
int SymGarbageCollection(tagFUNC *func);
void GlobalOptimize(tagFUNC *func);
void OptFuncExpr(tagFUNC *func, int);
unsigned FgDoEarlyLateFlowOptsOnce(tagFUNC *func);
void DPPointsToAnalysis(tagFUNC *func);

extern volatile long AbortInProgress;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// Before each pass: leave when another thread gave up.
#define BEGIN_PASS()            \
    do {                        \
        if (AbortInProgress)    \
            ExitPass(0x80);     \
        tlsContext.line = 0;         \
    } while (0)
#define END_PASS() (tlsContext.line = 0)

// @ 0x101d4620 forced conv ?postprocess_CxxEH@@YIXPAUtagFUNC@@H@Z dead=1; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
tagFUNC *ReadDPCInvocation(tagSYMBOL *symbol)
{
    ModStartFunction(symbol);
    startproc(symbol);
    BEGIN_PASS();
    tagFUNC *func = RdrReadProc(tlsContext.funcSymbol);
    if (!func)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\main.c", 0x52a);
    tlsContext.func = func;
    END_PASS();
    ((int &)tlsContext.funcSymtab) = func->field_18;
    BEGIN_PASS();
    MscRVOProcessFunc(func);
    MscRVOCleanup(func);
    END_PASS();
    if (func->hasCxxEH) {
        BEGIN_PASS();
        precanon_CxxEH(func, 0, 0);
        CxxEH_canons(func, 0);
        postprocess_CxxEH(func, 0);
        END_PASS();
    }
    BEGIN_PASS();
    DPPrepareForInlining(func);
    Inline(func);
    END_PASS();
    if (tlsContext.optimizing && !FWvmSafe.value) {
        FgBuildFlowGraphMinimal(func, 0);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        if (tlsContext.blockCount >= 0x17ed0) {
            tlsContext.tls_dd00 = 1;
            tlsContext.optimizing = 0;
        }
        FgFreeExistingGraph(func);
    }
    tlsContext.tls_dcd0 = func;
    BEGIN_PASS();
    WrnEmitWarnings(func);
    END_PASS();
    MscFixGotoLinenumber(func);
    BEGIN_PASS();
    DPProcessStubBufferInfoAndContextErrorCheck(func);
    END_PASS();
    if (tlsContext.optimizing) {
        BEGIN_PASS();
        FgSimpleFoldCmps(func);
        FgBuildFlowGraph(func, 0);
        END_PASS();
        BEGIN_PASS();
        ItfBuildInterference(func);
        END_PASS();
        BEGIN_PASS();
        FgDFOReorderLoopRecogEx(func, 1, 0);
        MscRemoveAcyclicScopeEntryKills(func);
        END_PASS();
        BEGIN_PASS();
        SymGarbageCollection(func);
        END_PASS();
        BEGIN_PASS();
        GlobalOptimize(func);
        END_PASS();
        BEGIN_PASS();
        SymGarbageCollection(func);
        END_PASS();
        BEGIN_PASS();
        OptFuncExpr(func, 2);
        END_PASS();
        BEGIN_PASS();
        while (FgDoEarlyLateFlowOptsOnce(func))
            ;
        END_PASS();
    }
    func->field_e4_29 = 0;
    if (!tlsContext.tls_11598) {
        BEGIN_PASS();
        DPPointsToAnalysis(func);
        END_PASS();
    }
    return func;
}
