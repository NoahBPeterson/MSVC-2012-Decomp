// build: /Ob1 /Oy
#include "type_builder.h"
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key : 31;
    unsigned long resolved : 1;
    unsigned long l2Key;
    unsigned long GetL2Key() const;
};
struct tagSYMBOL {
    char field_0[0x14];
    unsigned long l1Key;      // 0x14
    char field_18[0x10];
    unsigned long key;        // 0x28
};
struct tagMOD {
    int field_0;
    void *field_4;
    int field_8;
    tagSSRMAP **ssrMap;
};

template <unsigned int Pool, class T>
T *__fastcall Allocate();

namespace TypeSystem {
typedef std::pair<tagMOD *, tagSYMBOL *> ModuleSymbol;
typedef std::unordered_multimap<unsigned long, ModuleSymbol, std::hash<unsigned long>, std::equal_to<unsigned long>,
                                UTCPoolAllocator<34, std::pair<unsigned long, ModuleSymbol> > >
    SymbolMapBase;
struct SymbolMap : SymbolMapBase {};

// @ 0x1011a670 open 90% regalloc: the original keeps this in ebx and spills the key; with the 8-aligned local needed for and esp,-8 our build never uses ebx, spills this, and the frame is 0x20 not 0x14
void Builder::AddSSRMapForVirtualFunctionSymbol(tagSYMBOL *symbol, tagSYMBOL *target, tagMOD *mod)
{
    unsigned long key = symbol->key;
    unsigned long l1Key = 0;
    tagSSRMAP *entry = mod->ssrMap[symbol->l1Key & 0x3ff];
    while (entry) {
        if (entry->GetL2Key() == key) {
            l1Key = entry->l1Key;
            break;
        }
        entry = entry->next;
    }
    // 8-aligned so the frame is double-aligned (and esp, -8) as in the original
    __declspec(align(8)) std::pair<const unsigned long, ModuleSymbol> value(l1Key, ModuleSymbol(mod, target));
    if (!ssrMap)
        ssrMap = static_cast<SymbolMap *>(Allocate<34, SymbolMapBase>());
    ssrMap->insert(std::move(value));
}
}
