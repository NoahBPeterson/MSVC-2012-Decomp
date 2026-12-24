// build: ltcg /GS
// Prepares the call graph for a profiled build: which functions get no counters, and which may not be inlined.
#include "accessors.h"

struct tagCALLGRAPHNODE;

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
    __forceinline T operator=(T other) { return value = other; }
};

struct tagMOD {
    tagMOD *next;
    char *name;                                         // 0x4
    char *path;                                         // 0x8
};
struct SectionName {
    int field_0;
    char *name;                                         // 0x4
};
#pragma pack(push, 1)
struct SymbolType {
    char field_0[0x4b];
    unsigned char kind;                                 // 0x4b
    char field_4c[0x12];
    SectionName *section;                               // 0x5e
    unsigned char storage;                              // 0x62
};
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    tagMOD *module;                                     // 0x8
    SymbolType *type;                                   // 0xc
    char field_10[0x10];
    unsigned attributes;                                // 0x20
    char field_24[0x12];
    unsigned char field_36;                             // 0x36
    char field_37[4];
    union {
        unsigned bits;                                  // 0x3b
        struct {
            unsigned field_3b : 10;
            unsigned isImported : 1;
            unsigned field_3c : 21;
        };
    };
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;                             // 0x58
    unsigned field_5c;                                  // 0x5c
    char field_60[0x20];
    tagSYMBOL *next;                                    // 0x80  the next function
    char field_84[0xa];
    int field_8e;                                       // 0x8e
    char field_92[0x1c];
    unsigned flags;                                     // 0xae
};
struct tagCALLGRAPHNODE {
    char field_0[0x18];
    int field_18;                                       // 0x18
    int field_1c;                                       // 0x1c
    char field_20[0x7e];
    char *data;                                         // 0x9e
    char field_a2[0x5a];
    unsigned flags;                                     // 0xfc
};
#pragma pack(pop)
enum { NOT_PROFILED = 0x80, NOT_PROBED = 0x100, NO_CODE = 0x800 };              // in tagSYMBOL::flags
enum { SYMBOL_NAKED = 0x400, SYMBOL_VIRTUAL = 0x2000, SYMBOL_OPAQUE = 0x400000 };    // in tagSYMBOL::attributes
enum { SYMBOL_IMPORTED = 0x400 };                                               // in tagSYMBOL::bits
enum { NODE_NOT_PROFILED = 0x10000 };                                           // in tagCALLGRAPHNODE::flags
enum { TYPE_FUNCTION = 7 };
enum { POOL_POGO = 0x14 };
enum { PROFILE_INSTRUMENT = 1, PROFILE_OPTIMIZE = 2 };
enum { HISTORY_INSTRUMENTED = 3 };

struct HISTORYRECORD {
    __int64 field_0[4];
    int event;                                          // 0x20
};

struct ModuleState {
    char field_0[0x84c];
    char *name;                                         // 0x84c
};
__declspec(thread) struct ThreadState {
    char field_0[8];
    ModuleState module;                                 // 0x8
    char field_858[0xdd24 - 0x858];
    tagSYMBOL *symbol;                                  // 0xdd24
    char field_dd28[0x1073c - 0xdd28];
    int profile;                                        // 0x1073c
} tls_0;

extern "C" {
__declspec(dllimport) void __stdcall PogoDbSetLogicalModuleFromName(const char *);
__declspec(dllimport) void __stdcall PogoDbUpdateHistory(HISTORYRECORD *, const char *);
int __cdecl memcmp(const void *, const void *, unsigned);
void *__cdecl memset(void *, int, unsigned);
}
#pragma function(memcmp)
#pragma intrinsic(memset)
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNtoskrnl;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoKmode;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> EntryOrderList;

char *getmem(unsigned, unsigned);
int __cdecl PogoPrint(int, const char *, ...);
void PogoCgAddImportEntries();
unsigned long PogoCgBuildPogoSymIdToSsrMap();
void PogoModuleInit(tagMOD *, unsigned short *);
tagCALLGRAPHNODE *CgAddNode(tagSYMBOL *);
int InlCanInlineDllImport(tagSYMBOL *, int);
int PogoMightInline(tagSYMBOL *);

CHECKED_READ(kind)
CHECKED_READ(storage)

// Marked in order.cpp; the linker needs to see here which registers it leaves alone.
__declspec(noinline) void PogoCgDontProbe(tagSYMBOL *symbol)
{
    if (tls_0.profile == PROFILE_OPTIMIZE)
        tls_0.profile = 0;
    symbol->flags |= NO_CODE | NOT_PROBED;
}

static __forceinline int Imported(tagSYMBOL *symbol)
{
    unsigned imported = symbol->isImported;
    __assume(imported <= 1);
    return imported != 0;
}
static __forceinline bool IsNamed(const char *name, const char *other, unsigned size) { return !memcmp(name, other, size); }
static __forceinline void Exclude(tagSYMBOL *symbol)
{
    PogoCgDontProbe(symbol);
    symbol->flags |= NOT_PROFILED;
}
static __forceinline bool IsDiscardedSection(tagSYMBOL *symbol)
{
    SymbolType *type = symbol->type;
    if (type && Read_kind(type) == TYPE_FUNCTION && (Read_storage(type) == 5 || Read_storage(type) == 8) && type->section) {
        char *name = type->section->name;
        return IsNamed(name, "INITPTGD", 9) || IsNamed(name, "INITKDBG", 9);
    }
    return false;
}
// Read through a pointer to the thread's state: the original has a copy of its own of the symbol for these tests.
static __forceinline tagSYMBOL *CurrentSymbol()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state->symbol;
}
static __forceinline bool IsLocalVirtual()
{
    if (Ltcg) return false;
    tagSYMBOL *symbol = CurrentSymbol();
    return (symbol->attributes & SYMBOL_VIRTUAL) && !(symbol->bits & SYMBOL_IMPORTED);
}
// @ 0x10208f60 open 86% other: with speed off; counts entry=0 fill; frame align pad; reg t785 eax only one copy is left: the original copies the symbol to eax for IsLocalVirtual, which leaves uninlined on the stack; the shape of that helper, reads of tls_0.symbol instead of the local and copyprop off lines there do not give it
void PogoCgInitCallGraph()
{
    PogoCgAddImportEntries();
    if (Ltcg) {
        if (PogoMasterFlag == PROFILE_INSTRUMENT) {
            HISTORYRECORD history;
            memset(&history, 0, sizeof(history));
            history.event = HISTORY_INSTRUMENTED;
            for (tagMOD *module = ModListHead; module; module = module->next) {
                ModuleState *state = &tls_0.module;
                __assume(state != 0);
                state->name = module->name;
                char *path = module->path;
                PogoDbSetLogicalModuleFromName(path);
                PogoDbUpdateHistory(&history, path);
            }
        }
        for (tagMOD *module = ModListHead; module; module = module->next) {
            ModuleState *state = &tls_0.module;
            __assume(state != 0);
            state->name = module->name;
            PogoModuleInit(module, 0);
        }
    }
    EntryOrderList = 0;
    NoCodeGenPass = 1;
    for (tls_0.symbol = Eentry_list; tls_0.symbol; tls_0.symbol = tls_0.symbol->next) {
        if (FPogoNtoskrnl
            && (IsNamed(tls_0.symbol->name, ".KeRaiseIrql", 13) || IsNamed(tls_0.symbol->name, ".KfRaiseIrql", 13)
                || IsNamed(tls_0.symbol->name, ".KeLowerIrql", 13)))
            Exclude(tls_0.symbol);
        if (FPogoKmode && IsDiscardedSection(tls_0.symbol))
            Exclude(tls_0.symbol);
        if (IsNamed(tls_0.symbol->name, "DllMain", 8))
            Exclude(tls_0.symbol);
        tagCALLGRAPHNODE *node = tls_0.symbol->node;
        if (!node)
            node = CgAddNode(tls_0.symbol);
        node->field_18 = 0;
        node->field_1c = 0;
        int uninlined = 0;
        int unprofiled = 0;
        const char *reason;
        tagSYMBOL *symbol = tls_0.symbol;
        if (!(symbol->field_5c & 0x20) || (Imported(symbol) && !symbol->field_8e)) {
            if (IsLocalVirtual())
                uninlined = 1;
            else
                unprofiled = 1;
            reason = 0;
        } else if (Imported(tls_0.symbol)) {
            if (!InlCanInlineDllImport(symbol, 1) || !(tls_0.symbol->field_36 & 1)) {
                reason = "unreferenced import";
                unprofiled = 1;
            }
        } else if (symbol->attributes & SYMBOL_OPAQUE) {
            reason = 0;
            unprofiled = 1;
        } else if (symbol->attributes & SYMBOL_NAKED) {
            reason = "naked";
            unprofiled = 1;
        } else if (!PogoMightInline(symbol)) {
            reason = "inlining prohibited";
            uninlined = 1;
        }
        if (unprofiled) {
            node->flags |= NODE_NOT_PROFILED;
            Exclude(tls_0.symbol);
            if (reason)
                PogoPrint(0x7f, "WRN:\t%s (%s) not profiled\n", tls_0.symbol->name, reason);
        } else if (uninlined) {
            tls_0.symbol->flags |= NOT_PROBED;
            if (reason)
                PogoPrint(0x7f, "WRN:\t%s (%s) won't be inlined\n", tls_0.symbol->name, reason);
        }
        node->data = getmem(POOL_POGO, 0x6e);
    }
    if (PogoMasterFlag == PROFILE_OPTIMIZE)
        PogoCgBuildPogoSymIdToSsrMap();
    NoCodeGenPass = 0;
}
