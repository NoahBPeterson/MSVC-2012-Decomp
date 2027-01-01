#include "fesymbol.h"
#include "type_builder.h"
#include "pool.h"
#include <unordered_map>
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key;
    unsigned long GetL2Key() const;
};
struct tagMOD {
    char field_0[12];
    tagSSRMAP **buckets;
};
template<int Pool, class T> T *Allocate();
namespace TypeSystem {
typedef std::pair<tagMOD *, tagSYMBOL *> VirtualSymbol;
typedef std::unordered_multimap<unsigned long, VirtualSymbol, std::hash<unsigned long>,
    std::equal_to<unsigned long>, UTCPoolAllocator<34, std::pair<unsigned long, VirtualSymbol> > > VirtualMap;

// @ 0x1011a670 forced 0,1,2,3,4,5,6,8,7; frame align on
void Builder::AddSSRMapForVirtualFunctionSymbol(tagSYMBOL *original, tagSYMBOL *copy, tagMOD *module)
{
    unsigned long key = original->key;
    unsigned long localKey = 0;
    for (tagSSRMAP *p = module->buckets[original->l1Key & 1023]; p; p = p->next) {
        if (p->GetL2Key() == key) {
            localKey = p->l1Key & 0x7fffffff;
            break;
        }
    }
    VirtualSymbol value(module, copy);
    if (!ssrMap)
        ssrMap = (SymbolMap *)Allocate<34, VirtualMap>();
    ((VirtualMap *)ssrMap)->insert(VirtualMap::value_type(localKey, value));
}
}
