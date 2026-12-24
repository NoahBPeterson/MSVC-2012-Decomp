// build: ltcg /Ob1
#include "type_builder.h"

struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
    tagMOD *module;
    char field_c[0x20];
    unsigned typeIndex;
    union { unsigned functionTypeIndex; tagRICHTYPE *type; };
    unsigned char kind;
    char field_35[0x23];
    struct tagCALLGRAPHNODE *node;
};
struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };
struct tagMOD {
    char field_0[0x3a0];
    tagRICHTYPE **types;
};

namespace TypeSystem {

// Stands in for the lookup in the module's hash table (src/typeSysInterface/get_type.cpp). Like the original it writes
// no memory, which is what lets the link share the two reads of symbol->kind around the call.
__declspec(noinline) tagRICHTYPE *GetType(tagMOD *module, unsigned id)
{
    return module->types ? module->types[id] : 0;
}

static __forceinline unsigned TypeIndex(tagSYMBOL *symbol, unsigned char kind)
{
    unsigned index = symbol->typeIndex;
    switch (kind) {
    case 4:
    case 14:
    case 16:
        index = symbol->functionTypeIndex;
    }
    return index;
}

// @ 0x101350a0 forced 0,1,2,11,3,6,7,9,10,12,13,14,4,5,8; conv ?AddEllipsisParameter@Builder@TypeSystem@@QAEXPAUtagSYMBOL@@PAUtagRICHTYPE@@@Z dead=0; prio t205 last
void Builder::TypeSymbolsInPrivateTable()
{
    if (!symbols)
        return;
    for (int i = 0; i < 0x400; ++i) {
        for (tagSYMBOL *s = symbols->buckets[i]; s; s = s->next) {
            s->type = GetType(s->module, TypeIndex(s, s->kind));
            if (s->kind == 4 || s->kind == 14)
                AddEllipsisParameter(s, s->type);
        }
    }
}
}
