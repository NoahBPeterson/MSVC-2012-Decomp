// Functions of batch 228: main.obj and dbg.obj.
#include "module.h"
#include "buffer.h"
#include "tuple.h"
#include <intrin.h>
#include "context.h"
#include "fesymbol.h"
#include "func.h"

struct tagFLOWGRAPH;
struct tagSYMBOL;

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };

struct SymbolAux {
    int field_0;
    void *field_4;
};


extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered, MSILLoweredReader, NoCodeGenPass, FWvmSafe;
extern volatile long AbortInProgress;

extern "C" void __fastcall ExitPass(unsigned long);
void __fastcall WvmInitFuncFlags(tagSYMBOL *);
tagFUNC *__fastcall RdrReadProc(tagSYMBOL *);
tagFUNC *__fastcall OtlRetrieveOutlinedProc(tagSYMBOL *);
tagFUNC *__fastcall MSILReadProc(tagMOD *, tagSYMBOL *);
int __fastcall WvmCheckFunc(tagFUNC *);
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *);
unsigned short *__fastcall und_namew(tagSYMBOL *, int);
void __cdecl error(int, ...);
void __fastcall MscUpdateMnUnmRatio(tagFUNC *);
int __fastcall OmpTransform(tagFUNC *);
void __fastcall MscRVOProcessFunc(tagFUNC *);
void __fastcall MscRVOCleanup(tagFUNC *);
void __fastcall init_ehinfo();
void __fastcall preprocess_EH(tagFUNC *, int);
void __fastcall CxxEH_canons(tagFUNC *, int);
void __fastcall postprocess_CxxEH(tagFUNC *, int);
void __fastcall FgCppDestructorMerge(tagFUNC *);
void __fastcall canon_SEH(tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void __fastcall FgFreeExistingGraph(tagFUNC *);
int __fastcall MscCheckAsm(tagFUNC *);
int __fastcall MscIsAsmOnly(tagFUNC *);
void __cdecl warning(unsigned, int, ...);

// The original reads this member again after testing it.
static __forceinline SymbolAux *Aux(tagSYMBOL *sym)
{
    SymbolAux *aux = (SymbolAux *)sym->field_b2;
    __assume(sym != 0);
    return aux;
}

// @ 0x10094940 forced 0,2,5,7,8,11,17,19,20,22,26,28,30,38,42,44,57,58,45,46,52,53,54,56,31,33,34,35,37,18,9,39,41,36,40/1,3,4,6,15,16,10,12,13,14,21,23,24,25,27,29,32,43,47,48,49,50,51,55; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?postprocess_CxxEH@@YIXPAUtagFUNC@@H@Z dead=1
tagFUNC *__fastcall dop2_GetInitialTuples()
{
    tagFUNC *func;

    WvmInitFuncFlags(tlsContext.funcSymbol);
    MSILLowered.value = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
    _ReadWriteBarrier();
    // The barriers make each arm read the thread's symbol and module again, as the original does.
    if (Aux(tlsContext.funcSymbol) && Aux(tlsContext.funcSymbol)->field_4) {
        _ReadWriteBarrier();
        func = OtlRetrieveOutlinedProc(tlsContext.funcSymbol);
    } else if (tlsContext.module->flags_388 & 4) {
        _ReadWriteBarrier();
        MSILLowered.value = MSILLoweredReader.value;
        func = MSILReadProc(tlsContext.module, tlsContext.funcSymbol);
    } else {
        _ReadWriteBarrier();
        func = RdrReadProc(tlsContext.funcSymbol);
    }

    if ((tlsContext.module->flags_398_u8 & 2) && !WvmCheckFunc(func))
        return 0;

    if ((func->flags_e8 & 0x800000) && (func->flags_e8 & 0x20000000)) {
        if (NoCodeGenPass.value)
            return 0;
        tagSYMBOL *sym = func->symbol;
        if (sym->field_3b & 0x400)
            sym = get_nonimport(sym);
        error(0x345, und_namew(sym, 0));
        return 0;
    }

    tlsContext.func = func;
    tlsContext.line = 0;
    ((void *&)tlsContext.funcSymtab) = func->symtab;
    if (func->flags_e6 & 1) {
        tlsContext.tls_dd00 = 1;
        tlsContext.optimizing = 0;
        tlsContext.favorSpeed = 0;
    }

    if (!NoCodeGenPass.value) {
        MscUpdateMnUnmRatio(func);
        if (func->flags_e8 & 0x400000)
            func->flags_e8 &= ~0x400000;
        else if (func->flags_e8 & 0x800000) {
            if (AbortInProgress)
                ExitPass(0x80);
            tlsContext.line = 0;
            int transformed = OmpTransform(func);
            tlsContext.line = 0;
            if (transformed)
                return 0;
        }
    }

    tlsContext.tls_db28 = 0;
    if (tlsContext.profileMode)
        tlsContext.tls_dd2c = 1;

    if (AbortInProgress)
        ExitPass(0x80);

    tlsContext.line = 0;
    MscRVOProcessFunc(func);
    MscRVOCleanup(func);
    tlsContext.line = 0;

    if (func->flags_e4 & 0x1800000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        tlsContext.tls_db28 = 0;
        init_ehinfo();
        preprocess_EH(func, 0);
        CxxEH_canons(func, 0);
        postprocess_CxxEH(func, 0);
        tlsContext.line = 0;
        if (tlsContext.optimizing && !FWvmSafe.value) {
            if (AbortInProgress)
                ExitPass(0x80);
            tlsContext.line = 0;
            FgCppDestructorMerge(func);
            tlsContext.line = 0;
        }
    }

    if (func->flags_e4 & 0x4000000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        canon_SEH(func);
        tlsContext.line = 0;
    }

    if (tlsContext.profileMode)
        tlsContext.tls_dd2c = 0;

    if (tlsContext.optimizing) {
        if (!FWvmSafe.value) {
            if (func->flags_e4 & 0x40) {
                if (MscCheckAsm(func)) {
                    if (!MscIsAsmOnly(func))
                        warning(4, 0x2e4);
                    tlsContext.tls_dd00 = 1;
                    tlsContext.optimizing = 0;
                }
                tlsContext.line = 0;
            }
        }
    }
    if (tlsContext.optimizing && !FWvmSafe.value) {
        FgBuildFlowGraphMinimal(func, false);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        if (tlsContext.blockCount >= 0x9c40) {
            tlsContext.tls_dd00 = 1;
            tlsContext.optimizing = 0;
        }
        FgFreeExistingGraph(func);
    }
    return func;
}

// ---------------------------------------------------------------------------
// dbg.obj: AddSubsection
// ---------------------------------------------------------------------------
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

namespace DebugInfoClasses {
using CPPCollectionClasses::Array;
using CPPCollectionClasses::Buffer;

template<int N>
class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    unsigned &Count() { return this->count; }
    __forceinline void AppendWord(unsigned short word)
    {
        const unsigned char *bytes = (const unsigned char *)&word;
        this->Append(bytes[0]);
        this->Append(bytes[1]);
    }
    __forceinline void AppendDWord(unsigned long value)
    {
        const unsigned short *words = (const unsigned short *)&value;
        AppendWord(words[0]);
        AppendWord(words[1]);
    }
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class RelocationArray : public Array<Relocation, 16, PoolAlloc0> {
public:
    unsigned &Count() { return this->count; }
};

class DebugSSubsection {
public:
    int kind;                                       // 0x00
    SymbolBuffer<1024> bytes;                       // 0x04
    RelocationArray relocations;                    // 0x418
};

struct DebugSSectionWriter {
    tagSYMBOL *section;                             // 0x00
    SymbolBuffer<4096> bytes;                       // 0x04
    Buffer<1024, PoolAlloc0> relocations;           // 0x1018
    unsigned relocationCount;                       // 0x1428
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned long lastSubsection;                   // 0x142c
    V7DebugSSectionWriter *next;                    // 0x1430
    unsigned long &LastSubsectionLength();
    void PadLastSubsection();
public:
    unsigned long AddSubsection(DebugSSubsection &sub);
};

}

