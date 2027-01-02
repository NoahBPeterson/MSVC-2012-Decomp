// Tree members from dbg.obj (module maps of the debug info writer).
#include "guid.h"
#include <map>
#include <utility>
#include "pool.h"

struct tagMOD;
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

// @ 0x1018bd50 forced 0,4,5,1,3,2; inline ??R?$less@PAUtagMOD@@@std@@QBE_NABQAUtagMOD@@0@Z no; conv ??R?$less@PAUtagMOD@@@std@@QBE_NABQAUtagMOD@@0@Z dead=0
template class std::_Tree<std::_Tmap_traits<tagMOD *, unsigned long, std::less<tagMOD *>,
                                           UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> >, false> >;

// @ 0x101b3070 forced 0,4,5,1,3,2; conv ??RLessGuid@IdScopeManager@@QBE_NABU_GUID@@0@Z dead=0
template class std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
                                           UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false> >;
