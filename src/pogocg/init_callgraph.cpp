// build: ltcg /GS
// Prepares the call graph for a profiled build: which functions get no counters, and which may not be inlined.
#include "module.h"
#include "accessors.h"
#include "context.h"
#include "fesymbol.h"

struct tagCALLGRAPHNODE;

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
    __forceinline T operator=(T other) { return value = other; }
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
tagCALLGRAPHNODE *CgAddNode(tagSYMBOL *, int);
int InlCanInlineDllImport(tagSYMBOL *, int);
int PogoMightInline(tagSYMBOL *);

CHECKED_READ(kind)
CHECKED_READ(storage)

// Marked in order.cpp; the linker needs to see here which registers it leaves alone.
__declspec(noinline) void PogoCgDontProbe(tagSYMBOL *symbol)
{
    if (tlsContext.profileMode == PROFILE_OPTIMIZE)
        tlsContext.profileMode = 0;
    symbol->flags_ae |= NO_CODE | NOT_PROBED;
}

static __forceinline int Imported(tagSYMBOL *symbol)
{
    unsigned imported = symbol->imported;
    __assume(imported <= 1);
    return imported != 0;
}
static __forceinline bool IsNamed(const char *name, const char *other, unsigned size) { return !memcmp(name, other, size); }
static __forceinline void Exclude(tagSYMBOL *symbol)
{
    PogoCgDontProbe(symbol);
    symbol->flags_ae |= NOT_PROFILED;
}
static __forceinline bool IsDiscardedSection(tagSYMBOL *symbol)
{
    SymbolType *type = (SymbolType *)symbol->segment;
    if (type && Read_kind(type) == TYPE_FUNCTION && (Read_storage(type) == 5 || Read_storage(type) == 8) && type->section) {
        char *name = type->section->name;
        return IsNamed(name, "INITPTGD", 9) || IsNamed(name, "INITKDBG", 9);
    }
    return false;
}
// Read through a pointer to the thread's state: the original has a copy of its own of the symbol for these tests.
static __forceinline tagSYMBOL *CurrentSymbol()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->funcSymbol;
}
static __forceinline bool IsLocalVirtual()
{
    if (Ltcg) return false;
    tagSYMBOL *symbol = CurrentSymbol();
    return (symbol->attributes_20 & SYMBOL_VIRTUAL) && !(symbol->bits & SYMBOL_IMPORTED);
}
// @ 0x10208f60 forced frame align pad; conv ?CgAddNode@@YIPAUtagCALLGRAPHNODE@@PAUtagSYMBOL@@H@Z dead=1; reg t794 eax
void PogoCgInitCallGraph()
{
    PogoCgAddImportEntries();
    if (Ltcg) {
        if (PogoMasterFlag == PROFILE_INSTRUMENT) {
            HISTORYRECORD history;
            memset(&history, 0, sizeof(history));
            history.event = HISTORY_INSTRUMENTED;
            for (tagMOD *module = ModListHead; module; module = module->next) {
                CContext *state = &tlsContext;
                __assume(state != 0);
                ((char *&)state->moduleName) = module->name_4_char;
                char *path = module->path;
                PogoDbSetLogicalModuleFromName(path);
                PogoDbUpdateHistory(&history, path);
            }
        }
        for (tagMOD *module = ModListHead; module; module = module->next) {
            CContext *state = &tlsContext;
            __assume(state != 0);
            ((char *&)state->moduleName) = module->name_4_char;
            PogoModuleInit(module, 0);
        }
    }
    EntryOrderList = 0;
    NoCodeGenPass = 1;
    for (tlsContext.funcSymbol = Eentry_list; tlsContext.funcSymbol; tlsContext.funcSymbol = tlsContext.funcSymbol->next_80) {
        if (FPogoNtoskrnl
            && (IsNamed(tlsContext.funcSymbol->name, ".KeRaiseIrql", 13) || IsNamed(tlsContext.funcSymbol->name, ".KfRaiseIrql", 13)
                || IsNamed(tlsContext.funcSymbol->name, ".KeLowerIrql", 13)))
            Exclude(tlsContext.funcSymbol);
        if (FPogoKmode && IsDiscardedSection(tlsContext.funcSymbol))
            Exclude(tlsContext.funcSymbol);
        if (IsNamed(tlsContext.funcSymbol->name, "DllMain", 8))
            Exclude(tlsContext.funcSymbol);
        tagCALLGRAPHNODE *node = tlsContext.funcSymbol->node;
        if (!node)
            node = CgAddNode(tlsContext.funcSymbol, 0);
        node->field_18 = 0;
        node->field_1c = 0;
        int uninlined = 0;
        int unprofiled = 0;
        const char *reason;
        tagSYMBOL *symbol = tlsContext.funcSymbol;
        if (!(symbol->field_5c & 0x20) || (Imported(symbol) && !symbol->field_8e)) {
            if (IsLocalVirtual())
                uninlined = 1;
            else
                unprofiled = 1;
            reason = 0;
        } else if (Imported(tlsContext.funcSymbol)) {
            if (!InlCanInlineDllImport(symbol, 1) || !(tlsContext.funcSymbol->field_36 & 1)) {
                reason = "unreferenced import";
                unprofiled = 1;
            }
        } else if (symbol->attributes_20 & SYMBOL_OPAQUE) {
            reason = 0;
            unprofiled = 1;
        } else if (symbol->attributes_20 & SYMBOL_NAKED) {
            reason = "naked";
            unprofiled = 1;
        } else if (!PogoMightInline(symbol)) {
            reason = "inlining prohibited";
            uninlined = 1;
        }
        if (unprofiled) {
            node->flags |= NODE_NOT_PROFILED;
            Exclude(tlsContext.funcSymbol);
            if (reason)
                PogoPrint(0x7f, "WRN:\t%s (%s) not profiled\n", tlsContext.funcSymbol->name, reason);
        } else if (uninlined) {
            tlsContext.funcSymbol->flags_ae |= NOT_PROBED;
            if (reason)
                PogoPrint(0x7f, "WRN:\t%s (%s) won't be inlined\n", tlsContext.funcSymbol->name, reason);
        }
        node->data = getmem(POOL_POGO, 0x6e);
    }
    if (PogoMasterFlag == PROFILE_OPTIMIZE)
        PogoCgBuildPogoSymIdToSsrMap();
    NoCodeGenPass = 0;
}
