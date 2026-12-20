// build: /Ob1
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagMOD {
    tagMOD *next;
    int field_4;
};
struct TlsState {
    char pad_0[0x850];
    tagMOD *currentMod;   // 0x850
    int currentModField4; // 0x854
};
extern __declspec(thread) TlsState tls_0;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern unsigned LtcgModuleCount;

namespace TypeSystem {
class Builder {
public:
    void BuildTypesForModule(tagMOD *);
    void TypeAllGlobalSymbols();
    void DestroyTypes();
    static void __fastcall BuildTypesIfNeeded();
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
int DoTypeOptimizations();

// @ 0x10135350 open 72% layout: same operations; the original is laid out in profile order (loop not rotated, esi pushed in the prologue, shared builder-test block placed first)
void __fastcall Builder::BuildTypesIfNeeded()
{
    if (DoTypeOptimizations() && LtcgModuleCount <= 0x6d6) {
        for (tls_0.currentMod = ModListHead.value; tls_0.currentMod; tls_0.currentMod = tls_0.currentMod->next) {
            tls_0.currentModField4 = tls_0.currentMod->field_4;
            if (DoTypeOptimizations())
                builder.value->BuildTypesForModule(tls_0.currentMod);
        }
        if (DoTypeOptimizations())
            builder.value->TypeAllGlobalSymbols();
    } else if (builder.value) {
        builder.value->DestroyTypes();
    }
}
}
