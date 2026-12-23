// Library tree member from vect_dd.obj.
#include <functional>
#include "pool.h"

struct tagDDSortedReferences;
struct Coefficient;
// The comparison of two node pointers stays out of line in the original.
namespace std {
template<> struct less<tagDDSortedReferences *> {
    __declspec(noinline) bool operator()(tagDDSortedReferences *const &left, tagDDSortedReferences *const &right) const;
};
}
bool std::less<tagDDSortedReferences *>::operator()(tagDDSortedReferences *const &left,
    tagDDSortedReferences *const &right) const
{
    return left < right;
}

#include <map>
#include <utility>
typedef std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > > CoefficientMap;

// @ 0x10168940 open 91% layout: loop rotated to a bottom test, and the comparator copy sits in a stack local
template class std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > >;
