// @ 0x101b2210 exact
// @ 0x10100150 forced frame align pad
// @ 0x10100170 forced frame align pad
// @ 0x101001a0 exact
// Library tree members from emit.obj.
#include "guid.h"
#include "pool.h"
#include <map>

struct tagMOD;
class IdScopeManager { public: struct LessGuid { bool operator()(const _GUID &, const _GUID &) const; }; };
template class std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >;
