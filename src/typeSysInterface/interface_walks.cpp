// build: /Ob1
#include "type_iterators.h"

struct BaseType {
    struct tagRICHTYPE *type;
    BaseType *next;
};
struct tagRICHTYPE {
    unsigned id;
    unsigned kind : 8;
    unsigned : 24;
    char field_8[8];
    BaseType *bases;
    tagRICHTYPE *unqualified;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagBV;
void SbvSetBit(tagBV *, unsigned long);

namespace TypeSystem {
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<34, tagRICHTYPE *> > TypeTable;
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
int IsCOMIUnknown(tagRICHTYPE *);
int IsWinRTPlatformObject(tagRICHTYPE *);

// @ 0x10134b40 forced 0,3,4,5,7,8,11,12,2,9,10,13,14,1,6
int IsCOMInterfaceType(tagRICHTYPE *type)
{
    if (type->kind != 3 && type->kind != 4)
        return 0;
    if (IsCOMIUnknown(type) || IsWinRTPlatformObject(type))
        return 1;
    while (type->kind == 5)
        type = type->unqualified;
    for (BaseType *base = type->bases; base; base = base->next)
        if (IsCOMInterfaceType(base->type))
            return 1;
    return 0;
}

// Read again at every use, as the original does: volatile keeps the load at the top of the loop.
static __forceinline TypeTable *Table()
{
    return *(TypeTable *volatile *)&typeTable.value;
}

// @ 0x10134c90 forced 0,1,3,4,7,5,6,2; speed off; counts entry=1000 bi@1.0=0:0:0 fill; frame align pad; reg _p$1 esi; reg _type$1 edi; reg t173 esi; slot _it$2692 -4; slot _end$2691 -8
void GetCOMInterfaceTypes(tagBV *types)
{
    for (tagRICHTYPE **p = Table()->first; ; ++p) {
        TypeTable::const_iterator end = { Table()->last }, it = { p };
        if (it == end)
            break;
        tagRICHTYPE *type = *p;
        if ((type->kind == 4 || type->kind == 3) && IsCOMInterfaceType(type))
            SbvSetBit(types, type->id);
    }
}

struct Vftable;
typedef std::vector<Vftable *, UTCPoolAllocator<34, Vftable *> > ChildTables;
struct Vftable {
    char field_0[8];
    tagRICHTYPE *owner;
    int field_c;
    ChildTables *children;
};

// @ 0x10190590 forced 0,3,4,2,5,6,7,8,1; speed off; counts entry=1000 bi@13.0=0:0:0 fill; reg _table$1 edi; slot _it$2771 -4; slot _end$2770 -8
Vftable *GetChildVftable(Vftable *table, tagRICHTYPE *type)
{
    if (table->owner == type)
        return table;
    Vftable *found = 0;
    if (table->children) {
        for (Vftable **p = table->children->first; ; ++p) {
            ChildTables::const_iterator end = { table->children->last }, it = { p };
            if (!(it != end))
                break;
            found = GetChildVftable(*p, type);
            if (found)
                break;
        }
    }
    return found;
}
}
