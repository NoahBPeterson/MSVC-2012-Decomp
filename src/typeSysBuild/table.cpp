#include "type_builder.h"
#include "context.h"

template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T, class Alloc> class vector {
public:
    T *first, *last, *limit;
    void push_back(const T &);
};
}
template<int Pool, class T> T *Allocate();
char *getmem(unsigned, unsigned);
enum tagMEMPOOL { TypePool = 34, TemporaryTypePool = 35 };
void freemem(tagMEMPOOL);
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
    char field_5[0x2b];
};
struct tagMOD {
    tagMOD *next;
    unsigned id;
    char field_8[0x398];
    void *types;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

namespace TypeSystem {
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<TypePool, tagRICHTYPE *> > TypeTable;
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
class LookupContext {
    tagRICHTYPE *CreateEmptyType();
};

// @ 0x101335c0 forced 0,2,1; frame align pad
tagRICHTYPE *LookupContext::CreateEmptyType()
{
    tagRICHTYPE *allocated = (tagRICHTYPE *)getmem(TypePool, sizeof(tagRICHTYPE));
    if (!typeTable.value)
        typeTable.value = Allocate<TypePool, TypeTable>();
    typeTable.value->push_back(allocated);
    tagRICHTYPE *type = allocated;
    type->kind = 0;
    type->id = typeTable.value->last - typeTable.value->first;
    return type;
}

// @ 0x1013b120 exact
void Builder::DestroyTypes()
{
    DestroyIntermediateDataStructures();
    field_0 = 0;
    typeTable.value = 0;
    for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
        ((unsigned &)tlsContext.moduleName) = mod->id;
        mod->types = 0;
    }
    freemem(TypePool);
    freemem(TemporaryTypePool);
}
}
