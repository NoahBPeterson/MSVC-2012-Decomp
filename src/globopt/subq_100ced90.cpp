// @ 0x100ced90 open 90% inline: all less calls stay out of line, while only three and an iterator comparison survive in the cold path
// build: ltcg
// Library map member from globopt.obj: _Tree::_Insert_hint for the tagBV map.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagBV;

namespace std {
typedef _Tree_val<_Tree_simple_types<pair<const unsigned int, tagBV *> > > BvTreeVal;
typedef _Tree_unchecked_const_iterator<BvTreeVal, _Iterator_base0> BvTreePos;

// Keep both iterator updates as calls so the compiler initializes the iterator before passing its address.
template<> BvTreePos &BvTreePos::operator--();
template<> BvTreePos &BvTreePos::operator++();

template<> __declspec(noinline) bool less<unsigned>::operator()(const unsigned &a, const unsigned &b) const
{
    return a < b;
}
}

template class std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
