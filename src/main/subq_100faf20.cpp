// The back end after its options are read: opens the IL of every module, reads the global symbols, the types and the
// initial values, then compiles.
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagILMAP { char field_0[0x24]; };
struct tagMOD {
    tagMOD *next;                                   // 0x000
    char *name;                                     // 0x004
    unsigned short *objectName;                     // 0x008
    char field_c[0x248];
    tagFILEMAPLIST *files;                          // 0x254
    tagOBJMAPLIST *objects;                         // 0x258
    tagILMAP globalMap;                             // 0x25c
    tagILMAP functionMap;                           // 0x280
    char field_2a4[0xc];
    int hasPch;                                     // 0x2b0
    char field_2b4[0x20];
    unsigned short *temporaryFile;                  // 0x2d4
    char field_2d8[0xb0];
    unsigned flags388;                              // 0x388
    int field_38c;
    unsigned short index;                           // 0x390
    unsigned flags394;                              // 0x394
};
enum tagMEMPOOL { POOL_27 = 0x27 };

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM, PogoMasterFlag, FPogoOverride, Ltcg, CilToObjPass;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> AllModulesSynchronousEH, OneModuleTargetsWinRT;
extern volatile long AbortInProgress;
extern unsigned short g_100176e0[];
extern char g_10017700[];

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static AccessControlled<tagMOD *, ValidateNoWorkerWrite> CompilerGeneratedModule;
};

namespace TypeSystem {
class Builder {
public:
    static void __fastcall BuildTypesIfNeeded();
    void ConnectVftablesWithTypes();
    void DestroyIntermediateDataStructures();
    int field_0;
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
void DumpTypesToFile();
void ReadDevirtualizationParametersFromFile();
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// The thread's state.
struct ThreadState {
    char pad_0[0x850];
    tagMOD *module;                                 // 0x850: the current module
    char *moduleName;                               // 0x854
    char pad_858[0xdcbc - 0x858];
    int pass;                                       // 0xdcbc: 0 between two passes
};
extern __declspec(thread) ThreadState tls_0;

tagILMAP *ModGetILMap(tagILMAP *map, tagFILEMAPLIST *files, tagOBJMAPLIST *objects, int kind);
void ilmap_open(unsigned short *name, unsigned short *extension, tagILMAP *map);
void IlOpen(tagILMAP *map, char *extension);
void read_gloil_header(tagILMAP *map);
bool CompileTargetsClr();
bool CompileTargetsWinRT();
void WvmInit();
void read_globsym();
void ModCheckPchTimestamp(tagMOD *module);
void PogoModuleInit(tagMOD *module, unsigned short *name);
extern "C" void __fastcall ExitPass(int code);
void AddFunctionsToEnclosingAggregateTypes();
void read_initil();
void dop2();
void freemem(tagMEMPOOL pool);
extern "C" __declspec(dllimport) int __cdecl _wremove(const unsigned short *name);

// The current module, and what is read from it: the original loads each of them again for every use.
static __forceinline tagMOD *CurrentModule()
{
    _ReadWriteBarrier();
    return tls_0.module;
}

// @ 0x100faf20 open 75% regalloc: with counts entry=1000 fill, frame align on, speed off, the block order, copyprop off for globalMap and eax/edx/ecx for current and objects, three places differ: movzx eax, cx for mov ax, cx, push 0 for the first push ebx, and one push 0 two instructions late
void MainContReal()
{
    if ((!tls_0.module || !(CurrentModule()->flags388 & 4)) && !P2IsCOM.value) {
        tagMOD *current = CurrentModule();
        unsigned short *name = Basename.value;
        tagOBJMAPLIST *objects = current->objects;
        _ReadWriteBarrier();
        int globalMap = 0x25c;                      // of the module; the original keeps it in a register
        ilmap_open(name, g_100176e0,
                   ModGetILMap((tagILMAP *)((char *)current + globalMap), current->files, objects, 0));
        current = CurrentModule();
        objects = current->objects;
        _ReadWriteBarrier();
        read_gloil_header(ModGetILMap((tagILMAP *)((char *)current + globalMap), current->files, objects, 0));
    }
    SymbolEmission::DeferSymbolEmission.value = true;
    if (CompileTargetsClr())
        SymbolEmission::DeferSymbolEmission.value = false;
    SymbolEmission::CompilerGeneratedModule.value = ModListHead.value;
    if (CilToObjPass.value)
        return;
    tagMOD *module;
    for (module = ModListHead.value; module; module = module->next) {
        tls_0.moduleName = module->name;
        if (module->temporaryFile)
            _wremove(module->temporaryFile);
    }
    int index = 0;
    for (module = ModListHead.value; module; module = module->next) {
        tls_0.moduleName = module->name;
        short number = (short)index;
        index++;
        module->index = number;
    }
    if (PogoMasterFlag.value || FPogoOverride.value) {
        if (AbortInProgress)
            ExitPass(0x80);
        tls_0.pass = 0;
        PogoModuleInit(ModListHead.value, ModListHead.value->objectName);
        tls_0.pass = 0;
    }
    WvmInit();
    if (!P2IsCOM.value) {
        read_globsym();
        if (!Ltcg.value) {
            for (tls_0.module = ModListHead.value; tls_0.module; tls_0.module = tls_0.module->next) {
                tls_0.moduleName = tls_0.module->name;
                IlOpen(ModGetILMap(&tls_0.module->functionMap, tls_0.module->files, tls_0.module->objects, 3),
                       g_10017700);
            }
        }
    }
    AllModulesSynchronousEH.value = 1;
    for (module = ModListHead.value; module; module = module->next) {
        tls_0.moduleName = module->name;
        if (!(module->flags394 & 0x2000)) {
            AllModulesSynchronousEH.value = 0;
            break;
        }
    }
    OneModuleTargetsWinRT.value = CompileTargetsWinRT();
    TypeSystem::Builder::BuildTypesIfNeeded();
    for (tls_0.module = ModListHead.value; tls_0.module; tls_0.module = tls_0.module->next) {
        tls_0.moduleName = tls_0.module->name;
        if (tls_0.module->hasPch)
            ModCheckPchTimestamp(tls_0.module);
    }
    AddFunctionsToEnclosingAggregateTypes();
    read_initil();
    if (TypeSystem::builder.value && TypeSystem::builder.value->field_0) {
        TypeSystem::builder.value->ConnectVftablesWithTypes();
        TypeSystem::DumpTypesToFile();
        TypeSystem::ReadDevirtualizationParametersFromFile();
        TypeSystem::builder.value->DestroyIntermediateDataStructures();
    }
    dop2();
    freemem(POOL_27);
}
