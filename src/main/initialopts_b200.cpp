// The first passes over a function: buffer checks, inlining, exception handling set-up, warnings and the run-time
// checks, then the flow graph when the global optimiser is on.
#include "context.h"
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
struct tagSYMBOL {
    char field_0[4];
    const char *name;                       // 0x04
    char field_8[0x20 - 8];
    unsigned flags;                         // 0x20
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 0x04
    unsigned opcode;                        // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;                    // 0x0d: bit 0: an instruction
};
struct Block {
    char field_0[0x1c];
    Tuple *first;                           // 0x1c
    Tuple *last;                            // 0x20
};
struct tagFLOWGRAPH { Block *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;                      // 0x00
    char field_4[4];
    tagFLOWGRAPH *blocks;                   // 0x08
    char field_c[0x2c - 0xc];
    void *regions;                          // 0x2c
    char field_30[0xe4 - 0x30];
    union {
        unsigned flags;                     // 0xe4
        struct {
            unsigned bits_0 : 21;
            unsigned eh : 1;                // 0x200000
            unsigned ehBefore : 1;          // 0x400000: eh, as it was after inlining
            unsigned bit_23 : 1;
            unsigned bit_24 : 1;
            unsigned bit_25 : 1;            // bit 24, as it was after inlining
            unsigned bits_26 : 6;
        };
    };
    unsigned flags2;                        // 0xe8
};
struct tagMOD {
    char field_0[0x388];
    unsigned flags_388;
    char field_38c[0x394 - 0x38c];
    unsigned short flags_394;
    unsigned char flags_396;                // bit 0: /GS
    unsigned char flags_397;
    unsigned flags_398;
};

extern volatile long AbortInProgress;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;

class StackPack { public: void __thiscall DetectCantPack(tagFUNC *); };
class RefCounting { public: static void __fastcall FillRefInstrs(tagFUNC *); };

extern "C" void ExitPass(unsigned long);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
#pragma function(memcmp)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void PogoDecorateFG(tagFUNC *);
void GSOpt(tagFUNC *, int);
bool SSGetEEAlwaysPartialInline(tagSYMBOL *);
tagFUNC *PtInlGetRemainder(tagFUNC *);
void MscGlobalCtorPrePass(tagFUNC *);
int RdrUntangleExpressions(Tuple *, int &, int &);
void Inline(tagFUNC *);
void FgBuildFlowGraph(tagFUNC *, int);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void FgFreeExistingGraph(tagFUNC *);
void WvmInsertMPtrInit(tagFUNC *, int);
void GSShadowPtrParams(tagFUNC *);
void BGISecondPass(tagFUNC *);
void RgnCreateRegionTree(tagFUNC *);
void postprocess_SEH(tagFUNC *);
void EhSynchronousCleanup(tagFUNC *);
void EhStateNumbering(tagFUNC *);
unsigned ComputeAddressTaken(tagFUNC *, Tuple *);
void SehAddOptConstraints(tagFUNC *);
int GetWarnLevel(int);
void SetUserWarningLevel(short, short);
void WrnEmitWarnings(tagFUNC *);
void MscFixGotoLinenumber(tagFUNC *);
void RtcUninitMakeChecks(tagFUNC *);
void RtcInsertAllocaChecks(tagFUNC *);
void RgnCleanupInitialEh(tagFUNC *);
void PogoInsertPogoRTCallFromDllMain(tagFUNC *);
void FgSimpleFoldCmps(tagFUNC *);
void ItfBuildInterference(tagFUNC *);
void MscRemoveDeadArguments(tagFUNC *);
unsigned char FgEliminateTailRecursions(tagFUNC *);
void FgDFOReorderLoopRecogEx(tagFUNC *, int, int);
void MscRemoveAcyclicScopeEntryKills(tagFUNC *);
void MdmFlagUnsafeForStackPackParams(tagFUNC *);
int SymGarbageCollection(tagFUNC *);

// The start of a back-end pass: stop if the build is being aborted.
static __forceinline void BeginPass()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
}
static __forceinline void EndPass() { tlsContext.line = 0; }

// @ 0x100961b0 forced 0,4,5,7,8,12,16,25,27,37,41,42,44,45,49,50,51,55,56,60,61,62,76,77,79,81,83,87,88,92,97,100,108,110,125,28,29,31,32,33,34,36,101,103,105,107,111,112,114,115,116,118,120,122,124,66,68,70,71,72,74,75,57,59,93,94,96,84,86,89,91,13,15,78,82,9,11,17,19,20,21,22,23,24,38,39,40,67~,52,54,63,65,53,64/1,2,3,6,10,14,18,26,30,35,43,46,47,48,58,69,73,80,85,90,95,98,99,102,104,106,109,113,117,119,121,123; conv ?DetectCantPack@StackPack@@QAEXPAUtagFUNC@@@Z dead=0; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void dop2_InitialOptsAndSetup(tagFUNC *func)
{
    if (PogoMasterFlag.value) {
        BeginPass();
        PogoDecorateFG(func);
        EndPass();
    }
    if (tlsContext.module->flags_396 & 1) {
        BeginPass();
        GSOpt(func, 0);
        EndPass();
    }
    if (SSGetEEAlwaysPartialInline(func->symbol)) {
        BeginPass();
        PtInlGetRemainder(func);
        EndPass();
    }
    if (func->symbol->flags & 0x400000) {
        BeginPass();
        MscGlobalCtorPrePass(func);
        EndPass();
    }
    if (tlsContext.managed) {
        BeginPass();
        tagFLOWGRAPH *blocks = func->blocks;
        int changed = 0;
        Block *last = blocks->last;
        int depth = 0;
        Tuple *end = last->last;
        for (Tuple *t = blocks->first->first->next; t != end; ) {
            Tuple *next = t->next;
            if (t->flags & 1)
                RdrUntangleExpressions(t, changed, depth);
            t = next;
        }
        EndPass();
    }
    BeginPass();
    Inline(func);
    EndPass();

    if (tlsContext.optimizing) {
        if (!FWvmSafe.value) {
            FgBuildFlowGraphMinimal(func, false);
            FgNumberBlocksHelper(func->blocks, func->symbol, 1);
            if (tlsContext.blockCount >= 98000) {
                tlsContext.tls_dd00 = 1;
                tlsContext.optimizing = 0;
            }
            FgFreeExistingGraph(func);
        }
        _ReadWriteBarrier();                // the original reads FWvmSafe again
        if (tlsContext.optimizing && !FWvmSafe.value) {
            BeginPass();
            ((StackPack *)0)->DetectCantPack(func);
            EndPass();
        }
    }
    func->ehBefore = func->eh;
    func->bit_25 = func->bit_24;
    if (tlsContext.managed) {
        if (!FWvmSafe.value && !(tlsContext.module->flags_388 & 4))
            WvmInsertMPtrInit(func, 0);
    }
    tlsContext.tls_dcd0 = func;
    if (tlsContext.module->flags_396 & 1) {
        BeginPass();
        GSShadowPtrParams(func);
        EndPass();
    }
    if (tlsContext.module->flags_398 & 0x78000000) {
        BeginPass();
        BGISecondPass(func);
        EndPass();
    }
    if (!tlsContext.managed)
        RgnCreateRegionTree(func);

    if (func->flags & 0x4000000) {
        BeginPass();
        postprocess_SEH(func);
        EndPass();
    } else if (!tlsContext.managed && (func->flags & 0xa00000)) {
        BeginPass();
        EndPass();
    }
    if (func->eh || (func->flags & 0x8800000)) {
        if (func->eh || (func->flags & 0x800000)) {
            BeginPass();
            EhSynchronousCleanup(func);
            EndPass();
        }
        if (func->flags & 0x8a00000) {
            BeginPass();
            EhStateNumbering(func);
            EndPass();
        }
        EndPass();
    } else if (func->flags & 0x4000000) {
        BeginPass();
        ComputeAddressTaken(func, func->blocks->first->first);
        SehAddOptConstraints(func);
        EndPass();
    }

    if (MSILLowered.value)
        return;
    int level = 0;
    if (func->flags2 & 0x80000000) {
        level = GetWarnLevel(0x2be);
        SetUserWarningLevel(0x2be, 13);
    }
    BeginPass();
    WrnEmitWarnings(func);
    EndPass();
    if (func->flags2 & 0x80000000)
        SetUserWarningLevel(0x2be, (short)level);
    MscFixGotoLinenumber(func);
    if (tlsContext.uninitChecks) {
        BeginPass();
        RtcUninitMakeChecks(func);
        EndPass();
    }
    if (tlsContext.rtcStackVerify || RTC_GZFlag.value) {
        BeginPass();
        RtcInsertAllocaChecks(func);
        EndPass();
    }
    if (func->flags & 0x4a00000) {
        if (func->regions) {
            BeginPass();
            RgnCleanupInitialEh(func);
            EndPass();
        }
    }
    if (PogoMasterFlag.value == 1) {
        if (!memcmp(func->symbol->name, "DllMain", 8))
            PogoInsertPogoRTCallFromDllMain(func);
    }
    if (tlsContext.optimizing) {
        BeginPass();
        FgSimpleFoldCmps(func);
        if (tlsContext.profileMode == 2)
            tlsContext.tls_10748 = 1;
        FgBuildFlowGraph(func, 0);
        EndPass();
        BeginPass();
        ItfBuildInterference(func);
        EndPass();
    }
    BeginPass();
    MscRemoveDeadArguments(func);
    EndPass();
    if (tlsContext.optimizing) {
        if (tlsContext.profileMode != 1) {
            BeginPass();
            FgEliminateTailRecursions(func);
            EndPass();
        }
        if (tlsContext.optimizing) {
            BeginPass();
            RefCounting::FillRefInstrs(func);
            EndPass();
            BeginPass();
            FgDFOReorderLoopRecogEx(func, 1, 0);
            MscRemoveAcyclicScopeEntryKills(func);
            EndPass();
            BeginPass();
            MdmFlagUnsafeForStackPackParams(func);
            EndPass();
            BeginPass();
            SymGarbageCollection(func);
            EndPass();
        }
    }
}
