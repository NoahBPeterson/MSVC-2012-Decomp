// The first and the last step of a compilation, each under a guard that reports a crash as an internal error.
// build: /GS /Zc:wchar_t-
#include <excpt.h>
#include <string.h>
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct _EXCEPTION_POINTERS;
int ExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
__declspec(noreturn) void assert(const unsigned short *, int);

struct tagMOD {
    tagMOD *next;
    void *field_4;
    char field_8[0x380];
    unsigned flags;                             // 2: made by this compiler run; 4: has managed code
};
struct tagSYMTAB { char field_0[0x1000]; };
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass, PogoMasterFlag, FPogoOverride, P2IsCOM, Ltcg, Argc;
extern AccessControlled<unsigned short **, ValidateNoWorkerWrite> Argv;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern tagMOD MainMod;
extern tagSYMTAB Symtab0;

void PogoModuleDone(int);
void obj_end();
void LiModuleEnd();
void MSILFinish(tagMOD *);
void InitializeMainThread();
void unconcat(unsigned short *);
void MscProcessSwitches();
void MscFltInit();
void LiInit();
void build_predef();
void LtcgCilToObj(int, unsigned short **);
extern "C" {
__declspec(dllimport) int __cdecl _wdupenv_s(unsigned short **, unsigned *, const unsigned short *);
__declspec(dllimport) void __cdecl free(void *);
__declspec(dllimport) int __cdecl _controlfp_s(unsigned *, unsigned, unsigned);
}

// @ 0x100f3580 forced 0,1,2,4,5,9,13,6,8,3,7/10,11,12; reg _mod$1 eax; ftail L9#1 off
void MainEnd()
{
    __try {
        if (!CilToObjPass.value && (PogoMasterFlag.value || FPogoOverride.value))
            PogoModuleDone(0);
        obj_end();
        LiModuleEnd();
        // every use reads the thread's variable again
#define CURRENT (*(tagMOD *volatile *)&tlsContext.module)
        for (CURRENT = ModListHead.value; CURRENT; CURRENT = CURRENT->next) {
            tlsContext.moduleName = CURRENT->field_4;
            tagMOD *mod = CURRENT;
            if (mod->flags & 4)
                MSILFinish(mod);
        }
    } __except (ExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\main.c", 0x287);
    }
}

// @ 0x100f8d70 forced 0,1,2,4,5,6,7,11,3/8,9,10; frame align pad; copyprop L26#5 off; copyprop L26#13 off
void MainInit(int argc, unsigned short **argv)
{
    __try {
        InitializeMainThread();
        Argc.value = argc;
        Argv.value = argv;
        if (!P2IsCOM.value) {
            unsigned short *flags = 0;
            _wdupenv_s(&flags, 0, L"MSC_CMD_FLAGS");
            unconcat(flags);
            free(flags);
            argc = Argc.value;                  // unconcat() has added the options of the variable
            argv = Argv.value;
        }
        MscProcessSwitches();
        _controlfp_s(0, 0x8001f, 0x8001f);
        if (CilToObjPass.value) {
            tlsContext.module = &MainMod;
            ModListHead.value = &MainMod;
            LtcgCilToObj(argc, argv);
            tlsContext.module = 0;
            ModListHead.value = 0;
        } else {
            if (!Ltcg.value) {
                tlsContext.module = &MainMod;
                ModListHead.value = &MainMod;
                tlsContext.module->flags |= 2;
            }
            memset(&Symtab0, 0, sizeof(Symtab0));
            MscFltInit();
            Seg_align.value = 16;
            LiInit();
            build_predef();
        }
    } __except (ExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\main.c", 0x192);
    }
}
