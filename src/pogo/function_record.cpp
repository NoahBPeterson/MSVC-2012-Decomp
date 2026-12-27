// build: /GS
// What the program database keeps of modules and functions: opening the module, a function's record and override, and
// inlining by the profile's counts.
#include "probe_info.h"

CHECKED_READ(node)

struct tagBV { int head; };
struct tagMOD {
    int field_0[2];
    const unsigned short *name;                         // 0x8
    char field_c[0x2f0 - 0xc];
    void *database;                                     // 0x2f0  the module in the program database
};
// A setting for one function that the program database holds.
struct FunctionOverride {
    unsigned optimizeSpeed : 1;
    unsigned bits_1 : 31;
    unsigned hasSpeed : 1;                              // 0x4
    unsigned bits_4_1 : 31;
};
struct ProfileSummary {
    char field_0[0x48];
    __int64 totalCount;                                 // 0x48
};
struct tagCALLGRAPHNODE : CallGraphNodeData {};
extern AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletely;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_dd08;                 // optimise the function for speed
extern __declspec(thread) int tls_10740;
enum { MAX_PATH_LENGTH = 0x104 };
enum { ERROR_NO_MODULE = 0xd };

void __fastcall PogoCloseDatabase();
void __fastcall PogoDatabaseInit(unsigned short *);
unsigned long __fastcall PogoLineNumber(tagFUNC *, Tuple *);
int __fastcall PogoAlwaysInline(tagSYMBOL *);
int __fastcall InlMightInlineEntry(tagSYMBOL *callee, tagSYMBOL *caller);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseFunction();
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseModule();
extern "C" __declspec(dllimport) int __stdcall PogoDbGenerateModuleName(const unsigned short *database, const unsigned short *module, unsigned short *name, int size);
extern "C" __declspec(dllimport) int __stdcall PogoDbGetLastError();
extern "C" __declspec(dllimport) void *__stdcall PogoDbGetLogicalModule();
extern "C" __declspec(dllimport) int __stdcall PogoDbReadFunctionOverride(FunctionOverride *);
extern "C" __declspec(dllimport) int __stdcall PogoDbSetFunction(const char *name, int);
extern "C" __declspec(dllimport) int __stdcall PogoDbSetLogicalModuleFromName(const unsigned short *);
extern "C" __declspec(dllimport) int __stdcall PogoDbSetModule(const unsigned short *);
extern "C" __declspec(dllimport) void __stdcall PogoDbWriteFunctionInfo(unsigned long line, unsigned countCount, unsigned,
    long entryCounter, const char *name, unsigned flags, int, unsigned, unsigned, int noGlobalMods, int noGlobalRefs, int);

// @ 0x10205650 forced 0,1,2,3,4,5,6,7,8,9,10,11; frame align pad
void __fastcall PogoModuleInit(tagMOD *module, unsigned short *database)
{
    PogoDatabaseInit(database);
    if (PogoDisableCompletely.value) {
        PogoCloseDatabase();
        return;
    }
    tls_10740 = tls_dd08;
    tls_1073c = PogoMasterFlag.value;
    if (!Ltcg.value)
        return;
    const unsigned short *name = module->name;
    if (!PogoDbSetLogicalModuleFromName(name)) {
        if (PogoDbGetLastError() == ERROR_NO_MODULE)
            fatal(0x180, name, PogoPGDName.value);
        if (!PogoIncrementalAllowed.value)
            fatal(0x12e, name, PogoPGDName.value);
        module->database = 0;
    } else {
        module->database = PogoDbGetLogicalModule();
    }
}

// @ 0x10205750 exact
void __fastcall PogoOverridePragStat(tagSYMBOL *symbol)
{
    unsigned short name[MAX_PATH_LENGTH];
    FunctionOverride setting;
    tagMOD *module = tls_850;
    if (!PogoDbGenerateModuleName(PogoPGDName.value, module->name, name, MAX_PATH_LENGTH) || !PogoDbSetModule(name))
        return;
    if (PogoDbSetFunction(symbol->name, 0)) {
        if (PogoDbReadFunctionOverride(&setting) && setting.hasSpeed)
            tls_dd08 = setting.optimizeSpeed;
        PogoDbCloseFunction();
    }
    PogoDbCloseModule();
}

// @ 0x102075c0 forced 0,18,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,2,19; shrinkwrap off
int __fastcall PogoShouldSpeculativeInline(tagCALLGRAPHNODE *node, __int64 count, tagSYMBOL *caller)
{
    tagSYMBOL *symbol = node->symbol;
    if (symbol->field_5c & 0x2000)
        return 1;
    if (symbol->flags & 1)
        return 0;
    int size = node->instrCount - node->field_d3;
    if (PogoAlwaysInline(symbol) || size < 1)
        return 1;
    if (symbol->field_20 & 0x80)
        return 0;
    if (symbol->field_34 == 4 && (symbol->field_3b & 0x8000) && Read_node(symbol)->bui.get_ipIsNoReturn())
        return 0;
    if (!InlMightInlineEntry(symbol, caller) || !tls_dd08 || size > 100)
        return 0;
    __int64 weight = count * node->field_d3;
    __int64 total = g_103fa244.value->totalCount;
    if (weight < total / 15)
        return 0;
    if (weight / size < total / 50)
        return 0;
    return 1;
}

// @ 0x10207db0 exact
void __fastcall PogoWriteFunctionInfo(tagFUNC *func, long entryCounter, int field_6)
{
    CallGraphNodeData *node = func->symbol->node;
    unsigned flags = 0;
    if (node->bit_11) {
        flags = 0x40000000;
    } else {
        tagSYMBOL *symbol = func->symbol;
        if (node->field_8)
            symbol = node->field_8;
        if ((symbol->field_3b & 0x1e0) == 0x60)
            flags = 0x80000000;
    }
    tagSYMBOL *symbol = node->symbol;
    const char *name = symbol->name;
    int noRefs = Read_node(symbol)->bui.get_ipNoGlobalStateRefs() && !Read_node(symbol)->bui.get_ipRefDerefParamsBv()->head;
    int noMods = Read_node(symbol)->bui.get_ipNoGlobalStateMods() && !Read_node(symbol)->bui.get_ipKillDerefParamsBv()->head;
    PogoDbWriteFunctionInfo(PogoLineNumber(func, 0), tls_107c0->countCount, tls_107c0->field_32, entryCounter,
                            name, flags, field_6, node->bit_4, node->bit_5, noMods, noRefs, 0);
}
