// @ 0x101ed1e0 exact
// build: ltcg /EHs-c- /D_HAS_EXCEPTIONS=0
// Library tree member from wpautl.obj: the hint-free insert of the warning table map.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
class WARNING_TABLE { public: int data[631]; };
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;
typedef std::_Tree_val<std::_Tree_simple_types<WarningMap::value_type> > WarningVal;

// The comparator and the iterator comparison are real calls in the original.
namespace std {
template<> __declspec(noinline) bool less<tagMOD *>::operator()(
    tagMOD *const &_Left, tagMOD *const &_Right) const
{
    return _Left < _Right;
}

// Declared only: no body in the file, so the call stays a call.
template<> bool _Tree_const_iterator<WarningVal>::operator==(
    const _Tree_const_iterator<WarningVal> &_Right) const;
}


void warning_insert(WarningMap &_Map, const WarningMap::value_type &_Val)
{
    _Map.insert(_Val);
}
