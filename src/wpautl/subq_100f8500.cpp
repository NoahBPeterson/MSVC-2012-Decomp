// @ 0x100f8500 exact
// Library tree member from wpautl.obj.
// _Nil_obj is the empty _Nil the insert helper is called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa94f), which is what the comparison knows it by.
#define _Nil_obj g_103fa94f
#include "pool.h"
#include <map>
#include "warningtable.h"

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning>, false> ModWarnTraits;
template class std::_Tree<ModWarnTraits>;
