// @ 0x101c3050 exact
// build: ltcg
// Library map members from globopt.obj. The comparator and the iterator comparison are real calls in
// the original, so they are kept out of line here.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagBV;

typedef std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;

namespace std {

typedef _Tree_simple_types<std::pair<unsigned int const, tagBV *> > BvValTypes;
typedef _Tree_val<BvValTypes> BvVal;

template<>
struct less<unsigned int> {
    __declspec(noinline) bool operator()(const unsigned int &_Left, const unsigned int &_Right) const
    {   // an empty comparator: the object address does not matter
        return _Left < _Right;
    }
};

template<>
bool _Tree_const_iterator<BvVal>::operator==(const _Tree_const_iterator<BvVal> &) const;

}

template class std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
