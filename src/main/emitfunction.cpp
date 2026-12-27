// The last passes over a function: from its flow graph to its encoded code.
#include "context.h"
struct BottomUpInformation {
    void __thiscall PublishFrame();
};
struct tagILFUNC {
    char field_0[0x50];
    BottomUpInformation bottomUp;       // 50
};
struct tagSYMBOL {
    char field_0[0x58];
    tagILFUNC *function;                // 58
};
struct tagFUNC {
    tagSYMBOL *symbol;                  // 0
    char field_4[0xe4 - 4];
    unsigned flags;                     // e4
};
struct tagMOD {
    char field_0[0x394];
    unsigned flags;                     // 394
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, PogoMasterFlag;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);

void MscClean(tagFUNC *);
void Schedule(tagFUNC *, int);
void LoFinalRunAtEnd(tagFUNC *);
void dop2_PostLowerPreRegAllocGlobalOpts(tagFUNC *);
void dop2_GlobalRegAlloc(tagFUNC *);
void dop2_CodegenUpdate(tagFUNC *);
void dop2_PostCodegenFlowOpts(tagFUNC *);
void dop2_CodegenFinish(tagFUNC *);
void dop2_FinalFlowOpts(tagFUNC *);
void PogoOptRemoveCodesegAnnotation(tagFUNC *);
void dop2_EncodeAndRelated(tagFUNC *);
void PogoFunctionDone(tagFUNC *);

// @ 0x10092050 forced 0,13,15,1,2,4,5,6,7,8,9,10,12,11/3,14; conv ?Schedule@@YIXPAUtagFUNC@@H@Z dead=1
void dop2_PreEncode(tagFUNC *func)
{
    if (tlsContext.optimizing && !FWvmSafe.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        MscClean(func);
        tlsContext.line = 0;
    }
    if (tlsContext.optimizing && !FWvmSafe.value && !(func->flags & 0x4000000) && !(tlsContext.module->flags & 0x4000000) &&
        !(func->flags & 0xa00000)) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        Schedule(func, 0);              // the second parameter is never read
        tlsContext.line = 0;
    }
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    LoFinalRunAtEnd(func);
    tlsContext.line = 0;
}

// @ 0x10093810 forced 0,1,4,7,9,11,13,12,2,3,5,6,8,10
void EmitFunction(tagFUNC *func)
{
    if (!(func->flags & 0x60000000)) {
        if (tlsContext.optimizing && !FWvmSafe.value) {
            dop2_PostLowerPreRegAllocGlobalOpts(func);
            dop2_GlobalRegAlloc(func);
        }
        dop2_CodegenUpdate(func);
        dop2_PostCodegenFlowOpts(func);
        dop2_CodegenFinish(func);
        if (tlsContext.optimizing && !FWvmSafe.value)
            dop2_FinalFlowOpts(func);
        else if (tlsContext.tls_1077c)
            PogoOptRemoveCodesegAnnotation(func);
        dop2_PreEncode(func);
        dop2_EncodeAndRelated(func);
        if (PogoMasterFlag.value)
            PogoFunctionDone(func);
    }
    if (func->symbol->function)
        func->symbol->function->bottomUp.PublishFrame();
}
