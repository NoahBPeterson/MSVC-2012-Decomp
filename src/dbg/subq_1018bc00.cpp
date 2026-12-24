// build: ltcg
// @ 0x1018bc00 forced 0,2,4,7,8,9,21,22,5,6,10,11,16,20,3,15,17,19,18/1,12,13,14
// std::_Tree<_Tmap_traits<pair<tagMOD *, unsigned long>, unsigned long, ...> >::_Insert_at
// from dbg.obj: the red-black fixup after inserting into the module-stamp map.
#include <xutility>
#include "pool.h"

// "map/set<T> too long": the original's merged string blob, named by its address.
extern const char g_1002793c[];
#define _Xlength_error(x) _Xlength_error(g_1002793c)
#include <map>
#undef _Xlength_error
#include <set>
#include <utility>

struct tagMOD;

typedef std::pair<tagMOD *, unsigned long> ModStamp;

typedef std::_Tree<std::_Tmap_traits<ModStamp, unsigned long, std::less<ModStamp>,
    UTCPoolAllocator<4, std::pair<ModStamp, unsigned long> >, false> > StampTree;

// The original link folded identical rotate bodies and kept the names of the set<unsigned long>'s: this tree's rotations are those calls.
typedef std::_Tree<std::_Tset_traits<unsigned long, std::less<unsigned long>,
    UTCPoolAllocator<4, unsigned long>, false> > KeySetTree;
struct KeySetAccess : KeySetTree {
    void RotateLeft(_Nodeptr node) { _Lrotate(node); }
    void RotateRight(_Nodeptr node) { _Rrotate(node); }
};

namespace std {
template <> __forceinline void StampTree::_Lrotate(_Nodeptr node)
{
    ((KeySetAccess *)this)->RotateLeft((KeySetAccess::_Nodeptr)node);
}
template <> __forceinline void StampTree::_Rrotate(_Nodeptr node)
{
    ((KeySetAccess *)this)->RotateRight((KeySetAccess::_Nodeptr)node);
}
}

template class std::map<ModStamp, unsigned long, std::less<ModStamp>,
    UTCPoolAllocator<4, std::pair<ModStamp, unsigned long> > >;
