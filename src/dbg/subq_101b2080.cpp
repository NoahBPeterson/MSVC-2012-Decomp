// build: ltcg
// @ 0x101b2080 forced frame align pad
// std::_Tree::insert(std::pair<_GUID, tagMOD *> &&) for the module map (dbg.obj).
// The _Leftish argument of _Insert_nohint is a constant false, so LTCG never
// materializes it (dead `push ecx` in the original).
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

typedef std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
                                    UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false> >
    ModTree;

template ModTree::_Pairib ModTree::insert<std::pair<_GUID, tagMOD *> >(std::pair<_GUID, tagMOD *> &&);
