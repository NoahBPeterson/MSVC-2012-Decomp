// @ 0x100ced90 open 78% inline: the original calls less (3 times) and one iterator comparison in its rare blocks; with those 4 calls forced, this in ebx and 0 in edi, the block order and the reloads after operator-- are left. With operator-- defined those match, but the first store to _Next is gone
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

// Not defined here: what it does to the iterator is unknown then, and the store that clears a new iterator stays, as
// in the original.
template<> BvTreePos &BvTreePos::operator--();
}

template class std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
