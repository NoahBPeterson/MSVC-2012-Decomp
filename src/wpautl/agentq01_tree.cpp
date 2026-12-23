// The original has no exception machinery, so the library's try/catch is compiled out.
#define _HAS_EXCEPTIONS 0
// Library tree member from wpautl.obj.
#include "pool.h"
#include <map>

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
class WARNING_TABLE { public: int data[631]; };
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;

// The copy constructor with an allocator, which copies a warning table node by node.
// @ 0x10136460 open 87% inline: _Tree_alloc's constructor is inlined here, the original calls it
template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> >;
