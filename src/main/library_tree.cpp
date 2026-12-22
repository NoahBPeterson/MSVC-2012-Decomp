// @ 0x100fa1a0 exact
// @ 0x100fa970 exact
// @ 0x100f2c90 forced frame align pad
// @ 0x100f32c0 exact
// @ 0x10097c50 forced 0,2,3,4,5,6,12,8,9,7,10,11,1
// @ 0x10097cd0 forced 0,2,4,5,7,1,6,3
// @ 0x1019ae30 forced 0,2,4,5,7,1,6,3
// Library tree members from main.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagSYMBOL;
struct tagMOD;
class WARNING_TABLE { public: short e[128][2]; };
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };
typedef tagSYMBOL *SymPtr;
typedef tagMOD *ModPtr;
template class std::map<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<SymPtr>, UTCPoolAllocator<48, std::pair<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > >;
template class std::map<ModPtr, WARNING_TABLE, std::less<ModPtr>, UTCPoolAllocator<48, std::pair<ModPtr, WARNING_TABLE> > >;
