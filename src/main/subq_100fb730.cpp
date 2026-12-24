// dop2 (main.obj): drive one compilation - open the IL streams, build the call graph, run WPA under LTCG,
// then hand the function list to the per-function pipeline.
class ValidateNoWorkerWrite;
class ValidateNoWorkerRead;
template <class T, class V> class AccessControlled { public: T value; };
template <class T, class V> class RaceToWrite { public: T value; };
template <class T> class InterlockedCounter { public: T value; };

struct tagCALLGRAPHNODE;
struct tagILMAP { int field_0, field_4, field_8; };
enum tagMEMPOOL { POOL_20 = 0x20 };
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;

struct tagMOD {
    tagMOD *next;                   // 0x00
    char *name;                     // 0x04
    char pad_8[0x254 - 8];
    tagFILEMAPLIST *files;          // 0x254
    tagOBJMAPLIST *objects;         // 0x258
    char pad_25c[0x268 - 0x25c];
    tagILMAP field_268;             // 0x268
    tagILMAP field_274;             // 0x274
    char pad_280[0x388 - 0x280];
    unsigned flags_388;              // 0x388
    char pad_38c[0x398 - 0x38c];
    unsigned flags_398;              // 0x398
};

extern __declspec(thread) tagMOD *tls_850;       // Module
extern __declspec(thread) char *tls_854;         // Modulename
extern __declspec(thread) int tls_dcbc;          // LineOffset

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;
extern volatile long AbortInProgress;
extern RaceToWrite<int, ValidateNoWorkerRead> FAnyGloboptEnabled;
extern InterlockedCounter<__int64> totalNumberOfMnFunc;
extern InterlockedCounter<__int64> totalNumberOfFunc;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern char g_1001770c[];
extern char g_10017718[];

void __fastcall CreateSpecialSymbols();
extern "C" void __fastcall ExitPass(unsigned long);
tagILMAP *__fastcall ModGetILMap(tagILMAP *map, tagFILEMAPLIST *files, tagOBJMAPLIST *objects, int kind);
void __fastcall IlOpen(tagILMAP *map, char *name);
void __fastcall IMetaLoadALink();
void __fastcall IMetaGetImportedMetaData();
void __fastcall ooBuildInheritanceGraph(tagMOD *m);
void __fastcall ModFreePendingNativeSymsReplacedByManaged();
void __fastcall IMetaCloseImportedScopes();
void __fastcall IMetaReleaseDispenserAndAlink();
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall WpaPrePass();
void __fastcall WpaClearScratchFields();
void __fastcall LtcgUpdateStatus();
void __fastcall SsrOrderInitializer();
void __fastcall CgBuildCallGraph();
void __fastcall InlInit();
void __fastcall ItfInit();
void __fastcall RtcInitSeg();
void __fastcall EncInit();
void __fastcall NColMdInitialize();
void __fastcall LiInit();
void __fastcall MscStoreMnUnmRatio();
void __fastcall DoMultithreadedCompilation();
void __fastcall PogoCgWpaPostPass();
void __fastcall BGIGlobalAnalysis();
void __fastcall BGIInit();
void __fastcall MscMakeDummyFuncSymbol();
void __cdecl warning(unsigned level, int number, ...);

static __forceinline void CheckAbort()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tls_dcbc = 0;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x100fb730 forced 0,1,5,6,8,9,10,16,17,19,21,25,26,31,35,37,39,41,42,43,47,49,2,3,4,22,24,48,20,27,28,30,44,11,12,13,14,15,18,38,40/7,23,29,32,33,34,36,45,46; shrinkwrap off
void dop2()
{
    if (!Ltcg.value) {
        for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
            tls_854 = tls_850->name;
        _ReadWriteBarrier();    // the module is loaded again after this store, not before it
            if (!(tls_850->flags_388 & 4)) {
                IlOpen(ModGetILMap(&tls_850->field_274, tls_850->files, tls_850->objects, 2), g_1001770c);
                IlOpen(ModGetILMap(&tls_850->field_268, tls_850->files, tls_850->objects, 1), g_10017718);
            }
        }
    }
    CreateSpecialSymbols();
    int metaLoaded = 0;
    CheckAbort();
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->name;
        _ReadWriteBarrier();
        if (((tls_850->flags_398 & 2) || ((tls_850->flags_398 & 8) && (int)tls_850->flags_398 >= 0))
            && !(tls_850->flags_388 & 4)) {
            if (!metaLoaded) {
                IMetaLoadALink();
                IMetaGetImportedMetaData();
                metaLoaded = 1;
            }
            ooBuildInheritanceGraph(tls_850);
        }
    }
    if (metaLoaded) {
        IMetaCloseImportedScopes();
        IMetaReleaseDispenserAndAlink();
        freemem(POOL_20);
    }
    tls_dcbc = 0;
    if (Ltcg.value)
        ModFreePendingNativeSymsReplacedByManaged();
    if (CGnodes.value) {
        CheckAbort();
        CgBuildCallGraph();
        tls_dcbc = 0;
    } else {
        SsrOrderInitializer();
    }
    InlInit();
    tls_850 = ModListHead.value;
    ItfInit();
    RtcInitSeg();
    if (Ltcg.value && !Fcvtcil.value) {
        CheckAbort();
        WpaPrePass();
        tls_dcbc = 0;
        WpaClearScratchFields();
    }
    if (BGIEnabled.value) {
        CheckAbort();
        BGIInit();
        tls_dcbc = 0;
    }
    CheckAbort();
    EncInit();
    tls_dcbc = 0;
    if (BGIEnabled.value)
        BGIGlobalAnalysis();
    if (PogoMasterFlag.value)
        PogoCgWpaPostPass();
    if (UseNewColor.value) {
        tls_850 = ModListHead.value;
        NColMdInitialize();
    }
    if (Ltcg.value) {
        LtcgUpdateStatus();
        if (PogoMasterFlag.value == 1 && !FAnyGloboptEnabled.value) {
            tls_850 = ModListHead.value;
            warning(1, 0x3c4);
        }
    }
    LiInit();
    totalNumberOfMnFunc.value = 0;
    totalNumberOfFunc.value = 0;
    if (CGnodes.value) {
        tls_850 = ModListHead.value;
        MscMakeDummyFuncSymbol();
    }
    DoMultithreadedCompilation();
    MscStoreMnUnmRatio();
}
