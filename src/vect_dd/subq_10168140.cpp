// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x10168140 forced 0,4,5,10,11,8,13,1,3,6,7,2/9,12
// Library tree member from vect_dd.obj: _Tree::_Insert_nohint for the map from sorted references
// to their range (tagDDSortedReferences * -> pair<int, int>).
// The comparator and the iterator comparison are real calls in the original, so they are
// kept out of line here.
#include "pool.h"
#include <map>
#include <utility>

struct tagDDSortedReferences;

typedef std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > > SortedRefMap;
typedef std::_Tree_val<std::_Tree_simple_types<
    std::pair<tagDDSortedReferences * const, std::pair<int, int> > > > SortedRefVal;

namespace std {
template <> __declspec(noinline) bool less<tagDDSortedReferences *>::operator()(
    tagDDSortedReferences *const &left, tagDDSortedReferences *const &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _Tree_const_iterator<SortedRefVal>::operator==(
    const _Tree_const_iterator<SortedRefVal> &right) const
{
    return this->_Ptr == right._Ptr;
}
}

template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > >;
