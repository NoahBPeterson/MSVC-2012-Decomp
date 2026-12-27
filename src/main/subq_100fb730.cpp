// dop2 (main.obj): drive one compilation - open the IL streams, build the call graph, run WPA under LTCG,
// then hand the function list to the per-function pipeline.
#include "context.h"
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
    tlsContext.line = 0;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x100fb730 forced 0,1,5,6,8,9,10,16,17,19,21,25,26,31,35,37,39,41,42,43,47,49,2,3,4,22,24,48,20,27,28,30,44,11,12,13,14,15,18,38,40/7,23,29,32,33,34,36,45,46; shrinkwrap off
void dop2()
{
    if (!Ltcg.value) {
        for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
            ((char *&)tlsContext.moduleName) = tlsContext.module->name;
        _ReadWriteBarrier();    // the module is loaded again after this store, not before it
            if (!(tlsContext.module->flags_388 & 4)) {
                IlOpen(ModGetILMap(&tlsContext.module->field_274, tlsContext.module->files, tlsContext.module->objects, 2), "ex");
                IlOpen(ModGetILMap(&tlsContext.module->field_268, tlsContext.module->files, tlsContext.module->objects, 1), "sy");
            }
        }
    }
    CreateSpecialSymbols();
    int metaLoaded = 0;
    CheckAbort();
    for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
        ((char *&)tlsContext.moduleName) = tlsContext.module->name;
        _ReadWriteBarrier();
        if (((tlsContext.module->flags_398 & 2) || ((tlsContext.module->flags_398 & 8) && (int)tlsContext.module->flags_398 >= 0))
            && !(tlsContext.module->flags_388 & 4)) {
            if (!metaLoaded) {
                IMetaLoadALink();
                IMetaGetImportedMetaData();
                metaLoaded = 1;
            }
            ooBuildInheritanceGraph(tlsContext.module);
        }
    }
    if (metaLoaded) {
        IMetaCloseImportedScopes();
        IMetaReleaseDispenserAndAlink();
        freemem(POOL_20);
    }
    tlsContext.line = 0;
    if (Ltcg.value)
        ModFreePendingNativeSymsReplacedByManaged();
    if (CGnodes.value) {
        CheckAbort();
        CgBuildCallGraph();
        tlsContext.line = 0;
    } else {
        SsrOrderInitializer();
    }
    InlInit();
    tlsContext.module = ModListHead.value;
    ItfInit();
    RtcInitSeg();
    if (Ltcg.value && !Fcvtcil.value) {
        CheckAbort();
        WpaPrePass();
        tlsContext.line = 0;
        WpaClearScratchFields();
    }
    if (BGIEnabled.value) {
        CheckAbort();
        BGIInit();
        tlsContext.line = 0;
    }
    CheckAbort();
    EncInit();
    tlsContext.line = 0;
    if (BGIEnabled.value)
        BGIGlobalAnalysis();
    if (PogoMasterFlag.value)
        PogoCgWpaPostPass();
    if (UseNewColor.value) {
        tlsContext.module = ModListHead.value;
        NColMdInitialize();
    }
    if (Ltcg.value) {
        LtcgUpdateStatus();
        if (PogoMasterFlag.value == 1 && !FAnyGloboptEnabled.value) {
            tlsContext.module = ModListHead.value;
            warning(1, 0x3c4);
        }
    }
    LiInit();
    totalNumberOfMnFunc.value = 0;
    totalNumberOfFunc.value = 0;
    if (CGnodes.value) {
        tlsContext.module = ModListHead.value;
        MscMakeDummyFuncSymbol();
    }
    DoMultithreadedCompilation();
    MscStoreMnUnmRatio();
}
