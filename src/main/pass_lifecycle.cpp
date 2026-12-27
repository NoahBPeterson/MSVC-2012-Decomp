#include "context.h"
struct tagSYMBOL;
struct tagFUNC {
    char field_0[0xe6];
    unsigned char flags_e6;
};
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
struct SymbolState {
    int field_0;
    int initialized;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xb2];
    // The test and the following dereference each read the pointer.
    SymbolState *volatile symbols;
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
enum tagMEMPOOL { Pool0, Pool1, Pool3 = 3, Pool8 = 8, Pool9, Pool11 = 11 };
enum FG_MERGE_ENUM { MergeDefault };
void freemem(tagMEMPOOL);
void LiCloseFunc(tagFUNC *);
void RegInit(tagSYMBOL *);
void SymInit();
void InlSetConsts();
void FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
void FgSimpleBranchPredict(tagFUNC *);
void FgFreeExistingGraph(tagFUNC *);
void CapInsertProbes(tagFUNC *);

// @ 0x100938d0 forced 0,2,4,5,1,3
void startproc(tagSYMBOL *symbol)
{
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    RegInit(symbol);
    tagSYMBOL *current = tlsContext.funcSymbol;
    if (!current->symbols || !current->symbols->initialized) {
        SymInit();
        tlsContext.labelNumber = 1;
    }
    InlSetConsts();
    tlsContext.line = 0;
}

// @ 0x10065ee0 exact
void endproc()
{
    LiCloseFunc(tlsContext.func);
    freemem(Pool3);
    freemem(Pool1);
    freemem(Pool9);
    freemem(Pool8);
    freemem(Pool11);
    if (!tlsContext.tls_6a8)
        freemem(Pool0);
    tlsContext.module = 0;
    tlsContext.moduleName = 0;
}

// @ 0x10091c10 forced 0,2,5,6,7,3,4,1
void dop2_PostCodegenFlowOpts(tagFUNC *func)
{
    tlsContext.keepOneSpecialLabel = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    if (tlsContext.optimizing && !FWvmSafe.value) {
        FgSimpleBranchPredict(func);
        FgFreeExistingGraph(func);
    }
    if (!(func->flags_e6 & 1))
        FgDoLateFlowOpts(func, MergeDefault);
    tlsContext.line = 0;
}

// @ 0x10097ca0 forced 0,4/1,2,3
void dop2_InsertProfileProbes(tagFUNC *func)
{
    if (tlsContext.module->flags & 0x1400) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        CapInsertProbes(func);
        tlsContext.line = 0;
    }
}
