// Starts the object file and runs the per-module setup of segment initialisers and line info.
#include "context.h"
struct tagMOD {
    tagMOD *next;
    void *symtab;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void EmitGlobalSymbols(int, int);
};
void obj_start();
void ProcessSegmentInits();
void InitFindGlobalReadySyms();
void LiModuleBegin(unsigned short *);
void EmitResetEmitLists();
// @ 0x100fbce0 forced 0,2,3,4,5,6,7,8,11,1,9,10; frame align pad; order F 0 900 < 901
void EncInit()
{
    tagMOD *saved = tlsContext.module;
    if (!saved)
        saved = ModListHead.value;
    obj_start();
    for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
        tlsContext.moduleName = tlsContext.module->symtab;
        ProcessSegmentInits();
    }
    tlsContext.module = saved;
    InitFindGlobalReadySyms();
    for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
        tlsContext.moduleName = tlsContext.module->symtab;
        LiModuleBegin((unsigned short *)tlsContext.module->symtab);
    }
    tlsContext.module = saved;
    if (Ltcg.value && SymbolEmission::DeferSymbolEmission.value)
        EmitResetEmitLists();
    SymbolEmission::EmitGlobalSymbols(0, 0);
    tlsContext.module = saved;
}
