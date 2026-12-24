// @ 0x10136ca0 forced 0,2,4,5,1,3; frame align on; reg symbol$1 ebx
// The restrictness node of a symbol, made on first use (ip-restrict.obj).
#include "nodes.h"

template<int Pool, class T> class UTCPoolAllocator;
template<int Pool, class T> T *Allocate();
template<int Pool, class T, class A> T *Allocate(A &&);
namespace std {
template<class T> struct less;
template<class K, class V> struct pair;
template<class K, class V, class C, class A, bool Multi> class _Tmap_traits;
template<class Traits> class _Tree {
public:
    unsigned count(const unsigned long &) const;
};
template<class K, class V, class C, class A> class map : public _Tree<_Tmap_traits<K, V, C, A, false> > {
public:
    V &operator[](K &&);
};
}

namespace InterProceduralRestrictAnalysis {
typedef std::map<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> > > SymbolMap;
struct Pending {
    char field_0[0x14];
    void *edges;
    void *effects;
    SymbolMap *symbols;
};
}

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    InterProceduralRestrictAnalysis::Pending *pending;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
extern __declspec(thread) tagFUNC *tls_dccc;

namespace InterProceduralRestrictAnalysis {

static __forceinline SymbolMap &Symbols(tagCALLGRAPHNODE *entry) { return *entry->pending->symbols; }
static __forceinline unsigned long Id(tagSYMBOL *symbol) { return symbol->id; }

RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol)
{
    tagCALLGRAPHNODE *entry = tls_dccc->symbol->entry;
    tagSYMBOL *created = symbol;            // a copy: its address is taken
    if (!entry->pending->symbols)
        entry->pending->symbols = Allocate<45, SymbolMap>();
    unsigned long id = symbol->id;
    SymbolMap &symbols = Symbols(entry);        // +id: each lookup gets a temporary of its own
    if (symbols.count(+id))
        return symbols[+id];
    RestrictnessNode *node = Allocate<45, SymbolRestrictnessNode>(created);
    Symbols(entry)[Id(created)] = node;
    return node;
}

}
