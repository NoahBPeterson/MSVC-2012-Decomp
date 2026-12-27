#include "context.h"
struct tagMOD { tagMOD *next; void *field_4; };
struct tagSYMBOL { tagSYMBOL *next; char *name; };
enum tagSSR_TYPE { ArtificialFunction = 14 };
enum tagMEMPOOL { TypePool = 39 };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
char *pstrdup(const char *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
namespace TypeSystem {
class Builder {
public:
    void MemoizeSymbolInHashTables(tagSYMBOL *);
    tagSYMBOL *MakeArtificialFunctionSymbol(const char *);
};

// @ 0x101a44b0 forced 0,4/1,2,3; frame align pad
tagSYMBOL *Builder::MakeArtificialFunctionSymbol(const char *name)
{
    tagMOD *module = tlsContext.module;
    if (!module) {
        module = ModListHead.value;
        if (module)
            tlsContext.moduleName = module->field_4;
        tlsContext.module = module;
    }
    tagSYMBOL *symbol = newsym(ArtificialFunction, TypePool);
    symbol->name = pstrdup(name, TypePool);
    SSSetKey(symbol, newkey());
    MemoizeSymbolInHashTables(symbol);
    tlsContext.module = module;
    return symbol;
}
}
