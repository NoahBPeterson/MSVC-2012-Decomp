// EncEmitFunc: the back end's tail for one function - per-funclet passes, then object emission.
#include "context.h"
struct tagSYMBOL;
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct tagFUNC;
struct Handler {
    unsigned field_0;
    int kind;           // +4
    char field_8[0x40];
    tagFUNC *func;      // +0x48
};
struct HandlerList {
    Handler *handler;
    HandlerList *next;
};
struct tagFUNC {
    tagSYMBOL *symbol;          // +0
    char field_4[0x2c];
    HandlerList *handlers;      // +0x30
    char field_34[0xb0];
    unsigned flags_e4;          // +0xe4
    unsigned flags;             // +0xe8
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void EmitSymbols();
    static void CreateEHTables(tagFUNC *);
};
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, int), ValidateNoWorkerWrite> obj_initfunc;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> obj_startcode, obj_stopcode;
extern AccessControlled<void (__fastcall *)(tagFUNC *), ValidateNoWorkerWrite> dbg_entry;

void __fastcall PogoPrepEncode(tagFUNC *);
void __fastcall RgnMdCompleteFunclets(tagFUNC *);
void LiMdFuncInit(tagFUNC *);
void initMD();
void __fastcall EncExpandLateIntrins(tagFUNC *);
void __fastcall EncCondCodes(tagFUNC *);
void __fastcall EncMainstreamAsm(tagFUNC *);
void __fastcall EncProcessSymbols(tagFUNC *);
void __fastcall SymSetOffsets(tagFUNC *);
void __fastcall WvmOptimizeOpcodes(tagFUNC *);
void __fastcall MdmEnsureFuncHotPatchable(tagFUNC *);
void EncMarkFuncsFirstInSegment(tagFUNC *);
void __fastcall MdPrepAdjustBranchLength(tagFUNC *);
void __fastcall WvmMdPrepAdjustBranchLength(tagFUNC *);
void __fastcall EncSetOffsets(tagFUNC *, unsigned char, unsigned char);
void __fastcall EncLengthenBranches(tagFUNC *);
void __fastcall UWCreateUnwindInfo(tagFUNC *);
void __fastcall Encode(tagFUNC *);
void LiListFunction(tagFUNC *);
void __fastcall EncEmitFuncDelayedEmit(tagFUNC *);

// The next funclet of the function after f, walking the function's list of exception states.
static __forceinline tagFUNC *NextFunclet(tagFUNC *root, tagFUNC *f, HandlerList *&list)
{
    for (;;) {
        if (f == root)
            f = 0;
        else
            list = list->next;
        if (tlsContext.managed || !list)
            break;
        int kind = list->handler->kind;
        if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
            break;
    }
    return list && !tlsContext.managed ? list->handler->func : 0;
}

// @ 0x1011b9b0 forced 0,1,2,4,6,7,9,10,11,12,13,14,15,16,17,18,8,19,20,21,22,23,25,26,27,28,29,30,31,32,33,34,24,35,36,37,39,40,42,43,44,46,47,48,49,50,51,52,53,54,55,45,56,57,58,59,60,62,63,64,65,66,67,68,69,70,71,61,72,73,74,76,77,78,80,81,83,84,85,86,87,88,89,90,91,92,93,94,95,96,82,75,79,38,41/3,5; conv ?LiMdFuncInit@@YIXPAUtagFUNC@@@Z dead=0; conv ?EncSetOffsets@@YIXPAUtagFUNC@@EE@Z dead=2; frame align on
void __fastcall EncEmitFunc(tagFUNC *func)
{
    if (func->flags_e4 & 0x80000)
        return;
    PogoPrepEncode(func);
    RgnMdCompleteFunclets(func);
    HandlerList *list;
    tagFUNC *saved;
    tagFUNC *f;
    list = func->handlers;
    saved = tlsContext.func;
    f = func;
    do {
        tlsContext.func = f;
        LiMdFuncInit(f);
        initMD();
        if (f->flags & 4)
            EncExpandLateIntrins(f);
        EncCondCodes(f);
        if (f->flags_e4 & 0x40)
            EncMainstreamAsm(f);
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
    list = func->handlers;
    saved = tlsContext.func;
    f = func;
    do {
        tlsContext.func = f;
        EncProcessSymbols(f);
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
    SymSetOffsets(func);
    if (tlsContext.managed)
        WvmOptimizeOpcodes(func);
    MdmEnsureFuncHotPatchable(func);
    EncMarkFuncsFirstInSegment(func);
    list = func->handlers;
    saved = tlsContext.func;
    f = func;
    do {
        tlsContext.func = f;
        _ReadWriteBarrier(); // keeps the store in front of the test, as in the original
        if (tlsContext.managed)
            WvmMdPrepAdjustBranchLength(f);
        else
            MdPrepAdjustBranchLength(f);
        EncSetOffsets(f, 0, 0);
        EncLengthenBranches(f);
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
    list = func->handlers;
    saved = tlsContext.func;
    f = func;
    do {
        tlsContext.func = f;
        EncSetOffsets(f, 1, 0);
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
    UWCreateUnwindInfo(func);
    if (!SymbolEmission::DeferSymbolEmission.value)
        SymbolEmission::CreateEHTables(func);
    list = func->handlers;
    saved = tlsContext.func;
    f = func;
    do {
        tlsContext.func = f;
        obj_initfunc.value(f->symbol, 0);
        if (!(f->flags_e4 & 0x80000) && !SymbolEmission::DeferSymbolEmission.value)
            SymbolEmission::EmitSymbols();
        obj_startcode.value();
        Encode(f);
        obj_stopcode.value();
        LiListFunction(f);
        dbg_entry.value(f);
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
    EncEmitFuncDelayedEmit(func);
}
