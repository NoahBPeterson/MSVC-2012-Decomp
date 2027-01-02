// build: ltcg /O2
// @ 0x101b21a0 exact
// std::_Tree_buy<std::pair<_GUID const, tagMOD *>,
//     UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >::_Buynode<std::pair<_GUID, tagMOD *> >
// for the module map (dbg.obj).
#include "guid.h"
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<4, _Tree_node<std::pair<_GUID const, tagMOD *>, void *> >,
    std::pair<_GUID const, tagMOD *>,
    std::pair<_GUID, tagMOD *> >(
        _Wrap_int,
        UTCPoolAllocator<4, _Tree_node<std::pair<_GUID const, tagMOD *>, void *> > &,
        std::pair<_GUID const, tagMOD *> *_Ptr,
        std::pair<_GUID, tagMOD *> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<_GUID const, tagMOD *>(std::move(_Val));
}
} // namespace std

template class std::map<_GUID, tagMOD *, IdScopeManager::LessGuid,
                        UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >;
