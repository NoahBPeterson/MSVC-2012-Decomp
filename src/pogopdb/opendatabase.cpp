// Opening the profile database for a compilation.
typedef unsigned short Wide;
struct tagMOD {
    int field_0;
    Wide *name;                                     // 0x4
};

// A global that only validated code may write.
class ValidateNoWorkerWrite {};
template <typename T, typename V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;         // 1: instrument, 2: optimise
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletely;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNoShare;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOverride;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
extern AccessControlled<Wide *, ValidateNoWorkerWrite> PogoPGDName;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern __declspec(thread) tagMOD *tls_850;          // the module being compiled

// The database's header.
struct DbHeader {
    char field_0[0xc];
    unsigned machine;                               // 0xc
    unsigned flags;                                 // 0x10
};
struct History {
    char field_0[0x20];
    int kind;                                       // 0x20
};

extern int g_103fa248;                              // set once the database is open
extern DbHeader *g_103fa244;
extern unsigned *g_103fa24c;                        // the targets of virtual calls, and how many
extern unsigned g_103fa250;
extern Wide g_102fad50[0x104];                      // the module's name in the database

extern "C" {
    __declspec(dllimport) unsigned __stdcall PogoDbGetDllVersion();
    __declspec(dllimport) int __stdcall PogoDbOpen(const Wide *name, int mode, int ltcg);
    __declspec(dllimport) DbHeader *__stdcall PogoDbReadHeader();
    __declspec(dllimport) int __stdcall PogoDbGetLastError();
    __declspec(dllimport) DbHeader *__stdcall PogoDbCreateGlobalStreams();
    __declspec(dllimport) int __stdcall PogoDbReadGlobalStreams();
    __declspec(dllimport) void __stdcall PogoDbGenerateModuleName(const Wide *pgd, const Wide *object, Wide *name, unsigned size);
    __declspec(dllimport) int __stdcall PogoDbSetModule(const Wide *name);
    __declspec(dllimport) History *__stdcall PogoDbReadHistory(History *prev);
    __declspec(dllimport) void __stdcall PogoDbReadVCallTargets(unsigned **targets, unsigned *count);
    __declspec(dllimport) int __cdecl _wunlink(const Wide *name);
}
__declspec(noreturn) void __cdecl fatal(int code, ...);
__declspec(noreturn) void __fastcall PogoDbFatal();

// @ 0x10217050 forced speed off; shrinkwrap off; counts entry=0 fill; reg t267 ecx
void __fastcall PogoOpenDatabase(Wide *pgd, Wide *object)
{
    if (PogoDbGetDllVersion() != 0x2b)
        fatal(0x135);
    if (g_103fa248) {
        if (PogoDisableCompletely.value)
            PogoMasterFlag.value = 0;
        return;
    }
    PogoPGDName.value = pgd;
    if (Ltcg.value && PogoMasterFlag.value == 1)
        _wunlink(PogoPGDName.value);
    int mode;
    if (PogoMasterFlag.value == 1)
        mode = 3;
    else
        mode = Ltcg.value ? 1 : 2;
    if (!PogoDbOpen(PogoPGDName.value, mode, Ltcg.value))
        PogoDbFatal();
    g_103fa248 = 1;
    g_103fa244 = PogoDbReadHeader();
    if (!g_103fa244) {
        if (PogoDbGetLastError() != 0x10)
            PogoDbFatal();
        if (PogoMasterFlag.value == 2)
            PogoDbFatal();
        g_103fa244 = PogoDbCreateGlobalStreams();
        if (!g_103fa244)
            PogoDbFatal();
        g_103fa244->machine = 0x8664;
    } else if (!FPogoOverride.value && g_103fa244->machine != 0x8664) {
        fatal(0x131, PogoPGDName.value);
    }
    PogoUsingSweepDataOrPGCSpaceOverflowed.value = g_103fa244->flags & 0x22000000;
    if (PogoMasterFlag.value == 1 && FPogoNoShare.value)
        g_103fa244->flags |= 0x1000000;
    if (!PogoDbReadGlobalStreams())
        PogoDbFatal();
    unsigned flags = g_103fa244->flags;
    if (flags & 0x40000000) {
        if (FPogoOverride.value)
            return;
        PogoDbFatal();
    }
    if (PogoMasterFlag.value == 2) {
        if (flags & 0x10000000) {
            PogoMasterFlag.value = 0;
            PogoDisableCompletely.value = 1;
            return;
        }
        if (flags & 0x4000000) {
            PogoMasterFlag.value = 0;
            PogoDisableCompletely.value = 1;
            return;
        }
    }
    if (!Ltcg.value)
        PogoDbGenerateModuleName(PogoPGDName.value, object, g_102fad50, 0x104);
    if (!PogoDbSetModule(g_102fad50))
        fatal(0x12e, tls_850->name, PogoPGDName.value);
    if (PogoMasterFlag.value == 2) {
        int kind = 5;
        for (History *h = PogoDbReadHistory(0); h; h = PogoDbReadHistory(h))
            kind = h->kind;
        if (!Ltcg.value && kind != 4) {
            tls_850 = ModListHead.value;
            fatal(0x132, PogoPGDName.value);
        }
        PogoDbReadVCallTargets(&g_103fa24c, &g_103fa250);
    }
}
