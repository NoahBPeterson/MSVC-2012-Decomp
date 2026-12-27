// The first pass of Pogo over a function: puts the probes in, or reads its profile and leaves the function alone if
// there is none that fits.
#include "context.h"
enum TyBaseType { TY_6 = 6 };
enum TyFEAlign { ALIGN_NONE = 0 };
class TupleType {
    unsigned bits;
    void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    TupleType(TyBaseType type, unsigned short size) { Init(type, size, ALIGN_NONE); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
enum { KIND_ENTRY = 0x17 };
class Tuple {
public:
    char field_0[0x20];
    unsigned short line;                                // 0x20

    static Tuple *FindNext(Tuple *, unsigned char kind);
};
struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a;                              // 0xa
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xc7];
    int pogoFunctionId;                                 // 0xc7
    char field_cb[0xfc - 0xcb];
    unsigned flags_fc;                                  // 0xfc
};
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    char field_8[0x58 - 8];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0xae - 0x5c];
    unsigned flags_ae;                                  // 0xae
};
#pragma pack(pop)
enum { CGN_HAS_PROFILE = 0x2000 };
enum { SYM_NOT_PROBED = 0x800 };
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x0
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x8
    int field_c[0xf];
    unsigned firstLine;                                 // 0x48
    int field_4c[0x26];
    unsigned flags;                                     // 0xe4
};
enum { FUNC_PROBED = 0x4000 };
struct tagPOGOCALLSITE {
    int field_0;
    tagFUNC *function;                                  // 0x4
    int field_8[3];
    int functionId;                                     // 0x14
    int field_18[3];
    unsigned short idCount;                             // 0x24
    unsigned short field_26;
    unsigned short field_28;
    unsigned short field_2a[3];
    unsigned short ownIdCount;                          // 0x30: before anything is inlined
    unsigned short field_32;
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;     // 1: instrument, 2: optimise with a profile
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;

extern "C" __declspec(dllimport) int __cdecl printf(const char *, ...);
extern "C" __declspec(dllimport) void __stdcall PogoDbWriteFunctionChecksum(long);
char *und_name_aux(tagSYMBOL *, int, int);
unsigned short *und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned level, int number, ...);
int __cdecl PogoPrint(int, const char *, ...);
tagSYM *SymMakeTmpVar(TupleType);
void SymPromoteTmpvar(tagSYM *, int);
void PogoAnnotateTuples(tagFUNC *);
void PogoEarlyBailout(tagFUNC *);
void PogoExpandValueProbes(tagFUNC *);
long PogoFgComputeChecksum(tagFUNC *);
int PogoGetProfileCount(unsigned id, __int64 *count);
int PogoNeedPathProfile(tagFUNC *);
void PogoProbedTupleMismatch(tagFUNC *);
int PogoReadCounts(tagFUNC *);
int PogoReadFG(tagFUNC *);
void PogoRemoveIllegalTuples(tagFUNC *);
void PogoRemoveProbes(tagFUNC *);
enum { LOG_ALL = 0x7f };

static __forceinline unsigned short Read_line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line <= 0xffff);
    return line;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    ((unsigned &)tlsContext.line) = Read_line(t);
    if (Read_line(t))
        ((unsigned &)tlsContext.sourceLine) = Read_line(t) + func->firstLine;
}

static __forceinline int Mode()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block->profileMode;
}

// @ 0x10203650 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?PogoReadCounts@@YIHPAUtagFUNC@@@Z dead=0
void PogoDecorateFG(tagFUNC *func)
{
    if (tlsContext.notProfiled) {
        SetLine(func, Tuple::FindNext(func->graph->first->first, KIND_ENTRY));
        if (FPogoDiagnose.value && !NoCodeGenPass.value)
            printf("Former C4952: '%s' : no profile data found in program database '%ws'.\n", func->symbol->name,
                   PogoPGDName.value);
    }
    if ((!tlsContext.optimizing || FWvmSafe.value) && Mode() == 2) {
        PogoPrint(LOG_ALL, "ERR:\t%s has global optimizations turned off; Pogo defeated\n",
                  und_name_aux(func->symbol, 0, 1));
        tlsContext.profileMode = 0;
    }
    if (!Mode()) {
        PogoEarlyBailout(func);
        return;
    }
    if (Mode() == 2) {
        tlsContext.callsite->function = func;
        tagCALLGRAPHNODE *node = func->symbol->node;
        tlsContext.callsite->functionId = node->pogoFunctionId;
        if (!(node->flags_fc & CGN_HAS_PROFILE)) {
            tlsContext.profileMode = 0;
            PogoEarlyBailout(func);
            return;
        }
    }

    tlsContext.branchesSplit = 0;
    PogoAnnotateTuples(func);
    if (Mode() == 1) {
        PogoDbWriteFunctionChecksum(PogoFgComputeChecksum(func));
        PogoExpandValueProbes(func);
        tlsContext.callsite->ownIdCount = tlsContext.callsite->idCount;
        tlsContext.callsite->field_32 = tlsContext.callsite->field_28;
        if (!(func->symbol->flags_ae & SYM_NOT_PROBED))
            func->flags |= FUNC_PROBED;
        if (PogoNeedPathProfile(func)) {
            tlsContext.tls_107e8 = SymMakeTmpVar(TupleType(TY_6, 8));
            tlsContext.tls_107e8->flags_a |= 4;
            SymPromoteTmpvar(tlsContext.tls_107e8, 0);
        } else {
            tlsContext.tls_107e8 = 0;
        }
    } else if (Mode() && PogoReadFG(func)) {
        if (!PogoReadCounts(func)) {
            PogoProbedTupleMismatch(func);
            return;
        }
        PogoExpandValueProbes(func);
        __int64 count;
        if (!PogoGetProfileCount(0, &count)) {
            if (!NoCodeGenPass.value) {
                warning(1, 0x3c3, und_namew(func->symbol, 0));
                PogoPrint(LOG_ALL, "ERR:\t%s was not probed; Pogo disabled\n", und_name_aux(func->symbol, 0, 1));
            }
            tlsContext.profileMode = 0;
            PogoRemoveProbes(func);
        } else if (!tlsContext.optimizing || FWvmSafe.value) {
            tlsContext.countsOnly = 1;
        }
    } else {
        if (PogoMasterFlag.value == 1) {
            warning(4, 0x3c0, und_namew(func->symbol, 0));
            PogoPrint(LOG_ALL, "INF:\t%s won't be profiled (too big)\n", und_name_aux(func->symbol, 0, 1));
        } else {
            tagCALLGRAPHNODE *node = func->symbol->node;
            if (node->flags_fc & CGN_HAS_PROFILE)
                node->flags_fc &= ~CGN_HAS_PROFILE;
            if (FPogoDiagnose.value && !NoCodeGenPass.value)
                printf("Former C4951: '%s' has been edited since profile data was collected, function profile data not used.\n",
                       func->symbol->name);
            PogoPrint(LOG_ALL, "ERR:\t%s has been edited; Pogo disabled\n", und_name_aux(func->symbol, 0, 1));
        }
        tlsContext.profileMode = 0;
        PogoExpandValueProbes(func);
        PogoRemoveProbes(func);
    }
    PogoRemoveIllegalTuples(func);
    tlsContext.decorated = 1;
}
