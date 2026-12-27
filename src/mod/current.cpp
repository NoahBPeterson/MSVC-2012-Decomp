// build: /Zc:wchar_t-
#include "mod.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> LtcgModule;
void assert(const unsigned short *, int);
void LtcgStartFunction(tagSYMBOL *);
void ModSetModuleFlags(tagMOD *);

// @ 0x10095c90 exact
void ModStartFunction(tagSYMBOL *sym)
{
    tlsContext.module = sym->module;
    tlsContext.moduleName = tlsContext.module->field_4;
    if (Ltcg.value)
        LtcgStartFunction(sym);
}

// @ 0x100f7820 forced 0,2/1
void ModSaveLtcgModule()
{
    if (LtcgModule.value)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\mod.c", 0xf7);
    else {
        LtcgModule.value = (tagMOD *)getmem(0, sizeof(tagMOD));
        ModSetModuleFlags(LtcgModule.value);
    }
}
