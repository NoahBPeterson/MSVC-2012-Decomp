// Functions of batch 228: main.obj, sehgenw.obj and dbg.obj.
#include "buffer.h"
#include "tuple.h"
#include <intrin.h>

struct tagFLOWGRAPH;
struct tagSYMBOL;

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };

struct SymbolAux {
    int field_0;
    void *field_4;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned field_20;                // 0x20
    char pad_24[0x17];                 // 0x24..0x3a
    unsigned field_3b;                // 0x3b
    char pad_3f[0x16];                 // 0x3f..0x54
    void *field_55;                   // 0x55
    char pad_59[0x59];                 // 0x59..0xb1
    SymbolAux *field_b2;              // 0xb2
};
struct tagMOD {
    char pad_0[0x388];
    unsigned char flags_388;          // 0x388
    char pad_389[0xf];                 // 0x389..0x397
    unsigned char flags_398;          // 0x398
};
struct tagFUNC {
    tagSYMBOL *symbol;                // 0x00
    char pad_4[4];
    tagFLOWGRAPH *graph;              // 0x08
    char pad_c[0x0c];
    void *field_18;                   // 0x18
    char pad_1c[0xc8];                // 0x1c..0xe3
    union {
        unsigned field_e4;            // 0xe4
        struct {
            char pad_e4[2];
            unsigned char field_e6;   // 0xe6
        } bytes;
    };
    unsigned field_e8;                // 0xe8
};
#pragma pack(pop)

extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered, MSILLoweredReader, NoCodeGenPass, FWvmSafe;
extern volatile long AbortInProgress;

extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) void *tls_f704;
extern __declspec(thread) int tls_dcbc, tls_dcf4, tls_1073c, tls_dd00, tls_dd08, tls_db28, tls_dd2c;
extern __declspec(thread) unsigned tls_dc50;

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
    SymbolAux *aux = sym->field_b2;
    __assume(sym != 0);
    return aux;
}

// @ 0x10094940 forced 0,2,5,7,8,11,17,19,20,22,26,28,30,38,42,44,57,58,45,46,52,53,54,56,31,33,34,35,37,18,9,39,41,36,40/1,3,4,6,15,16,10,12,13,14,21,23,24,25,27,29,32,43,47,48,49,50,51,55; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?postprocess_CxxEH@@YIXPAUtagFUNC@@H@Z dead=1
tagFUNC *__fastcall dop2_GetInitialTuples()
{
    tagFUNC *func;

    WvmInitFuncFlags(tls_dd24);
    MSILLowered.value = 0;
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
    _ReadWriteBarrier();
    // The barriers make each arm read the thread's symbol and module again, as the original does.
    if (Aux(tls_dd24) && Aux(tls_dd24)->field_4) {
        _ReadWriteBarrier();
        func = OtlRetrieveOutlinedProc(tls_dd24);
    } else if (tls_850->flags_388 & 4) {
        _ReadWriteBarrier();
        MSILLowered.value = MSILLoweredReader.value;
        func = MSILReadProc(tls_850, tls_dd24);
    } else {
        _ReadWriteBarrier();
        func = RdrReadProc(tls_dd24);
    }

    if ((tls_850->flags_398 & 2) && !WvmCheckFunc(func))
        return 0;

    if ((func->field_e8 & 0x800000) && (func->field_e8 & 0x20000000)) {
        if (NoCodeGenPass.value)
            return 0;
        tagSYMBOL *sym = func->symbol;
        if (sym->field_3b & 0x400)
            sym = get_nonimport(sym);
        error(0x345, und_namew(sym, 0));
        return 0;
    }

    tls_dccc = func;
    tls_dcbc = 0;
    tls_f704 = func->field_18;
    if (func->bytes.field_e6 & 1) {
        tls_dd00 = 1;
        tls_dcf4 = 0;
        tls_dd08 = 0;
    }

    if (!NoCodeGenPass.value) {
        MscUpdateMnUnmRatio(func);
        if (func->field_e8 & 0x400000)
            func->field_e8 &= ~0x400000;
        else if (func->field_e8 & 0x800000) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_dcbc = 0;
            int transformed = OmpTransform(func);
            tls_dcbc = 0;
            if (transformed)
                return 0;
        }
    }

    tls_db28 = 0;
    if (tls_1073c)
        tls_dd2c = 1;

    if (AbortInProgress)
        ExitPass(0x80);

    tls_dcbc = 0;
    MscRVOProcessFunc(func);
    MscRVOCleanup(func);
    tls_dcbc = 0;

    if (func->field_e4 & 0x1800000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        tls_db28 = 0;
        init_ehinfo();
        preprocess_EH(func, 0);
        CxxEH_canons(func, 0);
        postprocess_CxxEH(func, 0);
        tls_dcbc = 0;
        if (tls_dcf4 && !FWvmSafe.value) {
            if (AbortInProgress)
                ExitPass(0x80);
            tls_dcbc = 0;
            FgCppDestructorMerge(func);
            tls_dcbc = 0;
        }
    }

    if (func->field_e4 & 0x4000000) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_dcbc = 0;
        canon_SEH(func);
        tls_dcbc = 0;
    }

    if (tls_1073c)
        tls_dd2c = 0;

    if (tls_dcf4) {
        if (!FWvmSafe.value) {
            if (func->field_e4 & 0x40) {
                if (MscCheckAsm(func)) {
                    if (!MscIsAsmOnly(func))
                        warning(4, 0x2e4);
                    tls_dd00 = 1;
                    tls_dcf4 = 0;
                }
                tls_dcbc = 0;
            }
        }
    }
    if (tls_dcf4 && !FWvmSafe.value) {
        FgBuildFlowGraphMinimal(func, false);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        if (tls_dc50 >= 0x9c40) {
            tls_dd00 = 1;
            tls_dcf4 = 0;
        }
        FgFreeExistingGraph(func);
    }
    return func;
}

// ---------------------------------------------------------------------------
// sehgenw.obj: WvmEhCreateRetStubs
// ---------------------------------------------------------------------------
struct tagCORSIG;
struct tagTUPLIST {
    tagTUPLIST *next;                 // 0x00
    Tuple *tuple;                     // 0x04
};
struct tagSYM {
    TupleType type;                   // 0x00
    char pad_4[4];                    // 0x04
    unsigned char kind;               // 0x08
    char pad_9[3];                    // 0x09
    unsigned field_c;                 // 0x0c
};
struct tagBLOCK {
    char pad_0[0x20];
    Tuple *last;                      // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
enum tagMEMPOOL { MP_HEAP = 0 };

extern TupleType g_103fa154;
extern const unsigned long SymExtractOpcode[];

tagCORSIG *__fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *);
tagSYMBOL *__fastcall newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *__fastcall newlabel();

#pragma warning(disable: 4483)
extern "C" Tuple *__fastcall __identifier("?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")
    (unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
#pragma warning(default: 4483)

// @ 0x101b0ca0 open 90% frame: 0x10 frame against 0xc; the original drops dead arguments (Remove's second, MakeReturn's unused Tuple) and its block order is the profile's
void __fastcall WvmEhCreateRetStubs(tagTUPLIST *list, tagTUPLIST *other, tagFUNC *func)
{
    if (list->tuple->type.bits == g_103fa154.bits) {
        Tuple *label;
        if (other)
            label = Tuple::FindOrMakeAnAdjacentLabel(Tuple::FindPrevLabelOrInstr(other->tuple));
        else {
            label = Tuple::FindOrMakeAnAdjacentLabel(
                Tuple::FindPrevLabelOrInstr(func->graph->last->last));
            __identifier("?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")(
                0x621, g_103fa154, 0, 0, Tuple::InsertAfter, label);
        }
        for (tagTUPLIST *l = list; l; l = l->next) {
            Tuple::ReplaceBranchTarget(Tuple::FindNextInstr(l->tuple), label, 0);
            Tuple::Remove(l->tuple, 0);
        }
        return;
    }

    tagCORSIG *ret = WvmGetNontrivialRetTypeFromSig(func->symbol);
    tagSYMBOL *name = newname(func->symbol->field_3b & 0x1f, (unsigned short)(list->tuple->type.bits & 0xfff),
                              1, MP_HEAP, 4, 0);
    name->field_55 = ret;
    if (ret)
        name->field_20 |= 0x2000000;
    tagSYM *var = SymMakeUserVar(name);
    Tuple *prev = Tuple::FindPrevLabelOrInstr(func->graph->last->last);
    if (prev->flags & TUPLE_IS_INSTR) {
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(prev, label);
        prev = label;
    }
    __identifier("?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")(
        0x621, var->type, 0, 0, Tuple::InsertAfter, prev);
    Tuple::MakeUnaryNoDst(0x5c8 + (var->kind == 5 ? 0xd : 0), var->type,
                          Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                          Tuple::InsertAfter, prev);

    for (tagTUPLIST *l = list; l; l = l->next) {
        Tuple *t = l->tuple;
        Tuple *start = Tuple::FindPrevLabelOrInstr(t);
        Tuple *next = Tuple::FindNextLabelOrInstr(t);
        if (var->kind == 5) {
            if (start->opcode == 0x5d5 && var->field_c == start->src->sym->field_c)
                Tuple::Remove(start, 0);
            else
                Tuple::MakeUnaryNoDst(0x5db, t->type,
                                      Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                                      Tuple::InsertAfter, start);
        } else {
            if (start->opcode == 0x5c8 && var->field_c == start->src->sym->field_c)
                Tuple::Remove(start, 0);
            else
                Tuple::MakeUnaryNoDst(0x5ce, t->type,
                                      Tuple::MakeSym(SymExtractOpcode[var->kind], var->type, var),
                                      Tuple::InsertAfter, start);
        }
        Tuple::Remove(t, 0);
        if (next->opcode == 0x6ae)
            Tuple::ReplaceBranchTarget(next, prev, 0);
        else
            Tuple::MakeBranch(0x6ae, 0, prev, 0, 0, Tuple::InsertBefore, next);
    }
}

// ---------------------------------------------------------------------------
// dbg.obj: AddSubsection
// ---------------------------------------------------------------------------
extern const unsigned short g_100278d8[];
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

