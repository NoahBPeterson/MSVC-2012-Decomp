#include "nodes.h"
#include "context.h"

template<int Pool, class T> class UTCPoolAllocator;
template<int Pool, class T> T *Allocate();
template<int Pool, class T, class A, class B> T *Allocate(A &&, B &&);
namespace std {
template<class T, class A> class vector {
public:
    void push_back(const T &);
};
template<class T> struct less;
template<class K, class V> struct pair;
template<class K, class V, class C, class A, bool Multi> class _Tmap_traits;
template<class Traits> class _Tree {
public:
    unsigned count(const unsigned long &) const;
};
}

namespace InterProceduralRestrictAnalysis {
class RestrictToRestrictDependencyEdge;
class GlobalSideEffectNode;
typedef std::vector<GlobalSideEffectNode *, UTCPoolAllocator<45, GlobalSideEffectNode *> > Effects;
typedef std::vector<RestrictToRestrictDependencyEdge *,
    UTCPoolAllocator<45, RestrictToRestrictDependencyEdge *> > Edges;
typedef std::_Tree<std::_Tmap_traits<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> >, false> > SymbolMap;
struct Pending {
    char field_0[0x14];
    Edges *edges;
    Effects *effects;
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

namespace InterProceduralRestrictAnalysis {
// @ 0x101afcb0 exact
void AddPendingGlobalSideEffect(tagCALLGRAPHNODE *node, GlobalSideEffectNode *effect)
{
    if (!node->pending->effects)
        node->pending->effects = Allocate<45, Effects>();
    node->pending->effects->push_back(effect);
}

// @ 0x101372a0 forced 0,2,1; frame align pad
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent,
                                        RestrictnessNode *source)
{
    if (!node->pending->edges)
        node->pending->edges = Allocate<45, Edges>();
    // Reuses the dead parameter slot [ebp+8] for the temporary passed to push_back, matching the original.
    source = (RestrictnessNode *)Allocate<45, RestrictToRestrictDependencyEdge>(dependent, source);
    node->pending->edges->push_back((RestrictToRestrictDependencyEdge *&)source);
}

// @ 0x10136c50 forced 0,3,4,1,2
bool SymbolRestrictnessPending(tagSYMBOL *sym)
{
    SymbolMap *symbols = tlsContext.func->symbol->entry->pending->symbols;
    return symbols && symbols->count(sym->id);
}
}
