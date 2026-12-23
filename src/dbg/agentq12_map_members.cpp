// build: ltcg
// @ 0x1018b4b0 open 95% frame: 4-byte pad, needs frame:align=pad
// @ 0x1018bd90 open 91% frame: 4-byte pad, needs frame:align=pad
// @ 0x1018c8c0 open 93% frame: 4-byte pad, needs frame:align=pad
// Library map members from dbg.obj: the node maker of the module map and two inserts of a pair by rvalue.
// The insert templates belong to std::_Tree, the base of std::map, so they are named through it.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

// A scope id is a number, carried in a class of its own.
namespace CodeViewInfo {
struct CrossScopeId {
    unsigned long id;
    operator unsigned long() const { return id; }
};
}

typedef std::pair<tagMOD *, unsigned long> ModId;

typedef std::_Tree<std::_Tmap_traits<tagMOD *, unsigned long, std::less<tagMOD *>,
                                    UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> >, false> >
    ModTree;
typedef std::_Tree<std::_Tmap_traits<ModId, unsigned long, std::less<ModId>,
                                    UTCPoolAllocator<4, std::pair<ModId, unsigned long> >, false> >
    ScopeTree;

template class std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
                        UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > >;

template ModTree::_Pairib ModTree::insert<std::pair<tagMOD *, int> >(std::pair<tagMOD *, int> &&);
template ScopeTree::_Pairib ScopeTree::insert<std::pair<ModId, CodeViewInfo::CrossScopeId> >(
    std::pair<ModId, CodeViewInfo::CrossScopeId> &&);
