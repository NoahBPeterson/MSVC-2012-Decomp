// Tree members from dbg.obj (module maps of the debug info writer).
#include <map>
#include <utility>
#include "pool.h"

struct tagMOD;
struct _GUID {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

// @ 0x1018bd50 open 58% other: the original does not inline the std::less call in _Lbound, this STL does
template class std::_Tree<std::_Tmap_traits<tagMOD *, unsigned long, std::less<tagMOD *>,
                                           UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> >, false> >;

// @ 0x101b3070 open 95% other: the comparator temporary is a stack slot here, the original passes `this`
template class std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
                                           UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false> >;
