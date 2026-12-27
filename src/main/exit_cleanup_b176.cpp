// build: ltcg
// ExitCleanup (main.obj): closes the files of a compilation, deletes the unfinished object file and frees everything.
class ValidateNoWorkerWrite;
class NoValidation;
template<class T, class V> class AccessControlled { public: T value; };
template<class T> class InterlockedCounter { public: volatile T value; };
struct _iobuf;
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagILMAP {
    char *cursor;              // 0x00
    char *start;               // 0x04
    unsigned size;             // 0x08
};
struct tagMOD {
    tagMOD *next;              // 0x00
    void *context;             // 0x04
    char field_8[0x24c];
    tagFILEMAPLIST *files;     // 0x254
    tagOBJMAPLIST *objects;    // 0x258
    char field_25c[0xc];
    tagILMAP map_268;          // 0x268
    tagILMAP map_274;          // 0x274
    tagILMAP map_280;          // 0x280
    char field_28c[0x44];
    char *temporaryFile;       // 0x2d0: a file to delete
    char field_2d4[0xc];
    void **pdb;                // 0x2e0
    char field_2e4[0xa4];
    unsigned char flags_388;   // bit 0: pdb is open
};

struct PassState {
    char field_0[0x6e4];
    int field_6e4;
};
struct ThreadState {
    char field_0[8];
    PassState pass;            // 0x08
    char field_6f0[0x160];
    tagMOD *module;            // 0x850
    void *context;             // 0x854
};
__declspec(thread) ThreadState tls_0;

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> ObjDirty;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> Obj;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;
extern InterlockedCounter<long> Nerrors;
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOverride;
extern volatile long AbortInProgress;
extern "C" long __cdecl _InterlockedOr(volatile long *, long);
#pragma intrinsic(_InterlockedOr)
extern "C" __declspec(dllimport) int __cdecl fclose(_iobuf *);
extern "C" __declspec(dllimport) int __cdecl _wremove(const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl remove(const char *);
extern "C" __declspec(dllimport) int __cdecl PDBClose(void *);

__declspec(noreturn) void HardTerminate();
void DestroyThreadPool();
void PogoModuleDone(int);
void LtcgUnmapAllFiles();
void ModReleasePchs();
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void IlClose(tagILMAP *);
int DoAtExitFuncs();
void realfreefreedpools();
void CoffCleanupTmpFile();
enum tagMEMPOOL;
void freemem(tagMEMPOOL);

namespace TypeSystem {
class Builder {
public:
    void DestroyTypes();
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}

class InterlockedBoolean {
    volatile long value;
public:
    bool CheckAndSet();
};
extern InterlockedBoolean g_103e7fd8;               // whether the cleanup has begun
// Its own body (src/main/startup.cpp). It has only this one object, so the link puts the address into it and the caller
// passes no `this`.
__declspec(noinline) bool InterlockedBoolean::CheckAndSet()
{
    long previous = _InterlockedOr(&value, 1);
    return static_cast<bool>(previous);
}

#pragma warning(disable: 4483)          // __identifier with a string
// The class of a lambda in the original, under the name the compiler gave it. It captures nothing. A class with this name
// cannot be constructed, only copied.
class __identifier("<lambda_37e09a82e5576e7dadd302889fe8f668>") {};
typedef __identifier("<lambda_37e09a82e5576e7dadd302889fe8f668>") ReleaseAllocator;
struct MEMALLO { template<class F> static F ForEachAllocator(F); };

// @ 0x100fad00 forced 0,1,6,7,11,12,13,18,23,24,25,27,28,30,32,33,34,35,8,10,29,31/2,3,4,5,9,14,15,16,17,19,20,21,22,26; frame align on
__declspec(noinline) void __cdecl ExitCleanup(int failed)
{
    if (g_103e7fd8.CheckAndSet())
        return;
    if (failed) {
        PassState *state = &tls_0.pass;
        if (state && state->field_6e4)
            HardTerminate();
        _InterlockedOr(&AbortInProgress, 1);
        DestroyThreadPool();
    }
    if (!Ltcg.value) {
        for (tls_0.module = ModListHead.value; tls_0.module; tls_0.module = tls_0.module->next) {
            tls_0.context = tls_0.module->context;
            if (tls_0.module->flags_388 & 1)
                PDBClose(*tls_0.module->pdb);
            IlClose(ModGetILMap(&tls_0.module->map_274, tls_0.module->files, tls_0.module->objects, 2));
            IlClose(ModGetILMap(&tls_0.module->map_268, tls_0.module->files, tls_0.module->objects, 1));
            IlClose(ModGetILMap(&tls_0.module->map_280, tls_0.module->files, tls_0.module->objects, 3));
        }
        if (ObjDirty.value || Nerrors.value) {
            if (Obj.value)
                fclose(Obj.value);
            if (Obj_name.value)
                _wremove(Obj_name.value);
        }
    }
    if (failed && !CilToObjPass.value && (PogoMasterFlag.value || FPogoOverride.value))
        PogoModuleDone(1);
    for (tagMOD *module = ModListHead.value; module; module = module->next) {
        tls_0.context = module->context;
        if (module->temporaryFile)
            remove(module->temporaryFile);
    }
    if (Ltcg.value)
        LtcgUnmapAllFiles();
    ModReleasePchs();
    if (TypeSystem::builder.value) {
        TypeSystem::builder.value->DestroyTypes();
        freemem((tagMEMPOOL)0x27);
    }
    DoAtExitFuncs();
    if (!failed) {
        char lambda = 0;                // a class with this name cannot be constructed, only copied
        MEMALLO::ForEachAllocator(*(ReleaseAllocator *)&lambda);
        realfreefreedpools();
    }
    CoffCleanupTmpFile();
}

// A caller, so that the link passes the argument in ecx.
void CompilerPassDone(int failed)
{
    ExitCleanup(failed);
}
