// @ 0x101b2210 exact
// @ 0x10100150 forced frame align pad
// @ 0x10100170 forced frame align pad
// @ 0x101001a0 exact
// Library tree members from emit.obj.
#include "pool.h"
#include <map>

struct _GUID { unsigned long Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
struct tagMOD;
class IdScopeManager { public: struct LessGuid { bool operator()(const _GUID &, const _GUID &) const; }; };
template class std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >;
