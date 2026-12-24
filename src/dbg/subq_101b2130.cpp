// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101b2130 forced 0,2,3,9,21,22,1/4,5,6,7,8,10,11,12,13,14,15,17,18,19,20,16
// Library tree member from dbg.obj: std::_Tree<std::_Tmap_traits<_GUID, tagMOD *,
//     IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false>
//     >::_Insert_at<std::pair<const _GUID, tagMOD *> &, _Nodeptr>(bool, _Nodeptr,
//         std::pair<const _GUID, tagMOD *> &, _Nodeptr)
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
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

typedef std::pair<_GUID, tagMOD *> GuidMod;
typedef std::pair<const _GUID, tagMOD *> GuidEntry;
typedef std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, GuidMod> > GuidMap;
typedef std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
    UTCPoolAllocator<4, GuidMod>, false> > GuidTree;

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
template <> __forceinline void GuidTree::_Lrotate(_Nodeptr node)
{
    ((IndexMapAccess *)this)->RotateLeft((IndexMapAccess::_Nodeptr)node);
}
template <> __forceinline void GuidTree::_Rrotate(_Nodeptr node)
{
    ((KeySetAccess *)this)->RotateRight((KeySetAccess::_Nodeptr)node);
}
}

template GuidTree::iterator GuidTree::_Insert_at<GuidEntry &, GuidTree::_Nodeptr>(
    bool, GuidTree::_Nodeptr, GuidEntry &, GuidTree::_Nodeptr);
