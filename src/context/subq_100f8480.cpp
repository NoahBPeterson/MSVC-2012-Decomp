// context.obj: _Tree_unchecked_const_iterator::operator++ for the tagMOD -> WARNING_TABLE map.
#include "pool.h"
#include <map>
#include "warningtable.h"

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagMOD * const, WARNING_TABLE> > > WarningVal;

// The original keeps _Min out of line; a declaration keeps the call a call.
template<> __declspec(noinline) WarningVal::_Nodeptr WarningVal::_Min(WarningVal::_Nodeptr);

// @ 0x100f8480 forced 0,1,2,4,5,3,6,7
template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> >;
