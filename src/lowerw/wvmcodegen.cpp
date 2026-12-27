// Runs the passes that turn a function into CLR instructions.
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagMOD;
struct tagSYMBOL;
struct tagMOD {
    char field_0[0x388];
    unsigned char flags;
};
#pragma pack(push, 1)
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0xe0];
    union {
        unsigned flags;
        struct { char field_e4[2]; unsigned char field_e6; };
    };
};
#pragma pack(pop)
enum FG_MERGE_ENUM { FG_MERGE_0 };
enum tagMEMPOOL { POOL_8 = 8, POOL_15 = 15 };
extern volatile long AbortInProgress;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern "C" void __fastcall ExitPass(int);
void freemem(tagMEMPOOL);
void WvmFuncInit(tagFUNC *);
void MSILLower(tagFUNC *);
void WvmCanon(tagFUNC *);
void WvmTypeTmps(tagFUNC *);
void WvmLower(tagFUNC *);
void FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
void WvmLowerSwitches(tagFUNC *);
int WvmFuncReturnsByRef(tagSYMBOL *);
void WvmStackAllocByRefReturnValues(tagFUNC *);
void WvmCalculateStackLevels(tagFUNC *);
void WvmEliminateTmps(tagFUNC *);
void WvmFinLowerExcept(tagFUNC *);
void WvmStackAlloc(tagFUNC *);
void EncEmitFunc(tagFUNC *);
static __forceinline void BeginPass()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
}
static __forceinline void EndPass()
{
    tlsContext.line = 0;
}
// @ 0x100ef6e0 forced 0,2,4,6,8,10,11,12,16,22,24,26,30,32,34,27,29,28,31,33/1,3,5,7,9,13,14,15,17,18,19,20,21,23,25
void WvmCodegen(tagFUNC *func)
{
    WvmFuncInit(func);
    if (MSILLowered.value) {
        MSILLower(func);
    } else {
        BeginPass();
        WvmCanon(func);
        EndPass();
        BeginPass();
        WvmTypeTmps(func);
        EndPass();
        BeginPass();
        WvmLower(func);
        EndPass();
        tlsContext.inlining = 0;
        BeginPass();
        if (!(func->field_e6 & 1))
            FgDoLateFlowOpts(func, FG_MERGE_0);
        EndPass();
        if (tlsContext.tls_1243c) {
            BeginPass();
            WvmLowerSwitches(func);
            EndPass();
        }
    }
    if (FWvmSafe.value && !(tlsContext.module->flags & 4) && WvmFuncReturnsByRef(func->symbol)) {
        BeginPass();
        WvmStackAllocByRefReturnValues(func);
        EndPass();
    }
    BeginPass();
    WvmCalculateStackLevels(func);
    EndPass();
    BeginPass();
    WvmEliminateTmps(func);
    EndPass();
    if (func->flags & 0x4e00000) {
        BeginPass();
        WvmFinLowerExcept(func);
        EndPass();
    }
    BeginPass();
    WvmStackAlloc(func);
    EndPass();
    BeginPass();
    EncEmitFunc(func);
    EndPass();
    freemem(POOL_15);
    freemem(POOL_8);
}
