// The start of a function: clears what Pogo keeps for it, and finds its profile.
#include "context.h"
struct tagSYMBOL;
#pragma pack(push, 1)
struct tagMOD {
    int field_0;
    char *name;                                         // 0x4
    char field_8[0x2f0 - 8];
    void *database;                                     // 0x2f0: the module in the profile database
};
struct tagCALLGRAPHNODE {
    char field_0[0xfc];
    unsigned flags_fc;                                  // 0xfc
};
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x4
    tagMOD *module;                                     // 0x8
    char field_c[0x58 - 0xc];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0xae - 0x5c];
    unsigned flags_ae;                                  // 0xae
};
#pragma pack(pop)
enum { CGN_800 = 0x800, CGN_NO_DECISIONS = 0x10000 };
enum { SYM_NO_POGO = 0x80, SYM_400 = 0x400, SYM_NOT_PROBED = 0x800 };

struct tagPOGOCALLSITE {
    int field_0;
    int field_4;
    int field_8[2];
    int field_10;
    int field_14[2];
    int field_1c;
    int field_20;
    int field_24[5];
    unsigned flags_38;                                  // 0x38
};
union PGDFunctionFlags {
    unsigned short all;
    struct {
        unsigned speed : 1;
    };
};
struct PGDFunctionHeader {
    char field_0[0x16];
    unsigned short flags;                               // 0x16, PGDFunctionFlags
    unsigned short linkOrder;                           // 0x18
};
struct tagPGDFUNCRECORD;

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;     // 1: instrument, 2: optimise with a profile
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaTDPass;

char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoWriteLog(const char *, ...);
int __cdecl PogoPrint(int, const char *, ...);
tagPGDFUNCRECORD *PogoLocateFunction(tagSYMBOL *, int, tagMOD *);
extern "C" __declspec(dllimport) void __stdcall PogoDbSetLogicalModule(void *);
extern "C" __declspec(dllimport) void __stdcall PogoDbStartNewFunction();
enum { LOG_ALL = 0x7f };

static __forceinline void LogCompiling(const char *undecorated, const char *name, tagMOD *module)
{
    PogoWriteLog("\n-------------------------------------------------\nCompiling: %s (%s)\n(CONTEXT_VAR(Module) %s)\n",
                 undecorated, name, module->name);
}

// @ 0x10203ec0 exact
void PogoFunctionInit(tagSYMBOL *symbol)
{
    tlsContext.callsite = &(*(tagPOGOCALLSITE *)tlsContext.ownSite);
    tlsContext.callsite->field_0 = 0;
    tlsContext.callsite->field_4 = 0;
    tlsContext.callsite->field_10 = 0;
    tlsContext.callsite->flags_38 &= ~2;
    tlsContext.tls_10778 = 0;
    tlsContext.tls_1077c = 0;
    tlsContext.decorated = 0;
    tlsContext.tls_10748 = 0;
    tlsContext.tls_107ec = 0;
    tlsContext.tls_107c8 = 0;
    tlsContext.countsOnly = 0;
    tlsContext.separated = 0;
    tlsContext.rebuilding = 0;
    tlsContext.tls_107cc = 0;
    tlsContext.tls_107d0 = 0;
    tlsContext.tls_107d4 = 0;
    tlsContext.tls_10750 = 0;
    tlsContext.flakyCounts = PogoUsingSweepDataOrPGCSpaceOverflowed.value;
    tlsContext.tls_10764 = 0;
    tlsContext.tls_107e0 = 0;
    tlsContext.tls_1075c = 0;
    tlsContext.tls_107e4 = 0;
    tlsContext.zeroTripCounters = 0;
    tlsContext.tls_10758 = 0;
    tlsContext.graphChanges = 0;
    tlsContext.tls_10810 = 0;
    tlsContext.tls_107f0 = 0;
    tlsContext.hasSwitches = 0;
    tlsContext.dummyFlow = 0;
    tlsContext.splitCall = 0;
    tlsContext.notProfiled = 0;
    tlsContext.callsite->field_1c = 0;
    tlsContext.callsite->field_20 = 0;
    LogCompiling(und_name_aux(symbol, 0, 1), symbol->name, symbol->module);

    if (symbol->flags_ae & SYM_NO_POGO) {
        if (~symbol->flags_ae & SYM_400)
            PogoPrint(LOG_ALL, "ERR:\t%s was not profiled; Pogo disabled\n", und_name_aux(symbol, 0, 1));
        if (WpaBUPass.value)
            symbol->node->flags_fc |= CGN_NO_DECISIONS;
        tlsContext.profileMode = 0;
        return;
    }
    tlsContext.profileMode = PogoMasterFlag.value;
    if (tlsContext.profileMode == 1) {
        if (Ltcg.value)
            PogoDbSetLogicalModule(tlsContext.module->database);
        PogoDbStartNewFunction();
        return;
    }
    if (!PogoLocateFunction(symbol, 0, symbol->module)) {
        if (Ltcg.value || !(symbol->node->flags_fc & CGN_800)) {
            symbol->node->flags_fc |= CGN_NO_DECISIONS;
            tlsContext.notProfiled = 1;
            PogoPrint(LOG_ALL, "ERR:\t%s was not profiled; Pogo disabled\n", und_name_aux(symbol, 0, 1));
        }
        tlsContext.profileMode = 0;
        return;
    }
    if (!NoCodeGenPass.value) {
        PGDFunctionFlags flags;
        flags.all = ((PGDFunctionHeader *)tlsContext.tls_10814)->flags;
        tlsContext.favorSpeed = flags.speed;
    }
    PogoPrint(LOG_ALL, "OPT:\tOptimizing for %s\n", tlsContext.favorSpeed ? "Speed" : "Size");
    tlsContext.linkOrder = ((PGDFunctionHeader *)tlsContext.tls_10814)->linkOrder;
    if (Ltcg.value && WpaTDPass.value)
        PogoPrint(LOG_ALL, "OPT:\tLink order %d\n", tlsContext.linkOrder);
    if (symbol->flags_ae & SYM_NOT_PROBED) {
        PogoPrint(LOG_ALL, "WRN:\t%s was not probed; Pogo disabled\n", und_name_aux(symbol, 0, 1));
        tlsContext.profileMode = 0;
    }
}
