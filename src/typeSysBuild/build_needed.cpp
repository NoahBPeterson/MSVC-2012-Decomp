#include "context.h"
struct tagMOD { tagMOD *next; unsigned id; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> LtcgModuleCount;
namespace TypeSystem {
class Builder {
public:
    void BuildTypesForModule(tagMOD *);
    void TypeAllGlobalSymbols();
    void DestroyTypes();
    static void BuildTypesIfNeeded();
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
int DoTypeOptimizations();

// @ 0x10135350 forced 0,9,11,1,2,6,3,4,5,7,8,10; shrinkwrap off
void Builder::BuildTypesIfNeeded()
{
    if (DoTypeOptimizations() && LtcgModuleCount.value <= 1750) {
        for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
            ((unsigned &)tlsContext.moduleName) = tlsContext.module->id;
            if (DoTypeOptimizations())
                builder.value->BuildTypesForModule(tlsContext.module);
        }
        if (DoTypeOptimizations())
            builder.value->TypeAllGlobalSymbols();
    } else {
        if (builder.value)
            builder.value->DestroyTypes();
    }
}
}
