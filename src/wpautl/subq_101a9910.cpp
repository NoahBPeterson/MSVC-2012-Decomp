// @ 0x101a9910 forced 0,2,7,5,8,9,10,3,4,6,1
// Library tree member from wpautl.obj: _Tree_unchecked_const_iterator::operator-- for the
// tagMOD -> WARNING_TABLE map.
#include "pool.h"
#include <map>
#include "warningtable.h"

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagMOD * const, WARNING_TABLE> > > WarningVal;

template class std::_Tree_val<std::_Tree_simple_types<unsigned long> >;

// The original keeps _Max out of line; a declaration keeps the call a call.
template<> __declspec(noinline) WarningVal::_Nodeptr WarningVal::_Max(WarningVal::_Nodeptr);

template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> >;
