// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101b20c0 forced 0,4,5,6,7,8,13/1,2,3,9,10,11,12
// Library tree member from dbg.obj: std::_Tree<std::_Tmap_traits<_GUID, tagMOD *,
//     IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false>
//     >::_Insert_nohint(bool, std::pair<_GUID const, tagMOD *> &, node *)
#include "pool.h"
#include <map>
#include <string>
#include <utility>
#include <string.h>

struct tagMOD;
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

// The comparator is a call in the original.
__declspec(noinline) bool IdScopeManager::LessGuid::operator()(const _GUID &a, const _GUID &b) const
{
    const unsigned char *x = (const unsigned char *)&a, *y = (const unsigned char *)&b;
    for (int i = 0; i < 16; i++)
        if (x[i] != y[i])
            return x[i] < y[i];
    return false;
}

typedef std::pair<_GUID, tagMOD *> GuidMod;
typedef std::pair<const _GUID, tagMOD *> GuidEntry;
typedef std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, GuidMod> > GuidMap;
typedef std::_Tree_val<std::_Tree_simple_types<GuidEntry> > GuidVal;
typedef std::_Tree_val<std::_Tree_simple_types<unsigned long> > LongVal;

namespace std {

// The iterator's comparison and step are calls in the original, under the names of
// the instantiations they were folded with.
template<> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

template<> __forceinline bool _Tree_const_iterator<GuidVal>::operator==(
    const _Tree_const_iterator<GuidVal> &_Right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)_Right);
}

template<> _Tree_unchecked_const_iterator<LongVal> &_Tree_unchecked_const_iterator<LongVal>::operator--();

template<> __forceinline _Tree_unchecked_const_iterator<GuidVal> &
_Tree_unchecked_const_iterator<GuidVal>::operator--()
{
    --*(_Tree_unchecked_const_iterator<LongVal> *)this;
    return *this;
}

}

void AddGuid(GuidMap &map, const _GUID &guid, tagMOD *module)
{
    map.emplace(GuidMod(guid, module));
}
