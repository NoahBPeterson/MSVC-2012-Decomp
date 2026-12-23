// Starts the object file and runs the per-module setup of segment initialisers and line info.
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
struct ThreadState { char field_0[0x850]; tagMOD *mod; void *symtab; };
extern __declspec(thread) ThreadState tls_0;
#define tls_850 tls_0.mod
#define tls_854 tls_0.symtab
void obj_start();
void ProcessSegmentInits();
void InitFindGlobalReadySyms();
void LiModuleBegin(unsigned short *);
void EmitResetEmitLists();
// @ 0x100fbce0 forced 0,2,3,4,5,6,7,8,11,1,9,10; frame align pad; order F 0 900 < 901
void EncInit()
{
    tagMOD *saved = tls_850;
    if (!saved)
        saved = ModListHead.value;
    obj_start();
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->symtab;
        ProcessSegmentInits();
    }
    tls_850 = saved;
    InitFindGlobalReadySyms();
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->symtab;
        LiModuleBegin((unsigned short *)tls_850->symtab);
    }
    tls_850 = saved;
    if (Ltcg.value && SymbolEmission::DeferSymbolEmission.value)
        EmitResetEmitLists();
    SymbolEmission::EmitGlobalSymbols(0, 0);
    tls_850 = saved;
}
