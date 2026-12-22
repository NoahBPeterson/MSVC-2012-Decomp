// Library tree members from error.obj.
#include "pool.h"
#include <map>

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
class WARNING_TABLE { public: int data[631]; };
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;

// @ 0x100fb5e0 exact
// @ 0x100fb640 exact
template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> >;
