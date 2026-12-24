// build: ltcg
// @ 0x1018b560 forced 0,2,3,9,21,22,1/4,5,6,7,8,10,11,12,13,14,15,17,18,19,20,16
// std::_Tree<_Tmap_traits<tagMOD *, unsigned long, ...> >::_Insert_at from dbg.obj:
// the red-black fixup after inserting a node into the warning table map.
#include <xutility>
#include "pool.h"

// "map/set<T> too long": the original's merged string blob, named by its address.
extern const char g_1002793c[];
#define _Xlength_error(x) _Xlength_error(g_1002793c)
#include <map>
#undef _Xlength_error
#include <set>

struct tagMOD;

typedef std::_Tree<std::_Tmap_traits<tagMOD *, unsigned long, std::less<tagMOD *>,
    UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> >, false> > WarnTree;

// The original link folded identical rotate bodies and kept the names of the set<unsigned long>'s
// _Rrotate and the map<unsigned int, long>'s _Lrotate: this tree's rotations are those calls.
typedef std::_Tree<std::_Tset_traits<unsigned long, std::less<unsigned long>,
    UTCPoolAllocator<4, unsigned long>, false> > KeySetTree;
typedef std::_Tree<std::_Tmap_traits<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> >, false> > IndexMapTree;
struct KeySetAccess : KeySetTree {
    void RotateLeft(_Nodeptr node) { _Lrotate(node); }
    void RotateRight(_Nodeptr node) { _Rrotate(node); }
};
struct IndexMapAccess : IndexMapTree {
    void RotateLeft(_Nodeptr node) { _Lrotate(node); }
};

namespace std {
template <> __forceinline void WarnTree::_Lrotate(_Nodeptr node)
{
    ((IndexMapAccess *)this)->RotateLeft((IndexMapAccess::_Nodeptr)node);
}
template <> __forceinline void WarnTree::_Rrotate(_Nodeptr node)
{
    ((KeySetAccess *)this)->RotateRight((KeySetAccess::_Nodeptr)node);
}
}

template class std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
    UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > >;
