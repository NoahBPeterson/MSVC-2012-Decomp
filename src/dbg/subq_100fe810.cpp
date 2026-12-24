// build: ltcg
// @ 0x100fe810 forced 0,1,2,4,8,3/5,6,7; lines docs/forced/100fe810.txt
// std::vector<_List_unchecked_iterator<...>, _Wrap_alloc<UTCPoolAllocator<4, ...> > >::_Insert_n
// from dbg.obj: the bucket vector of a map<char const *, unsigned int>.
#define _HAS_EXCEPTIONS 0      // no try block in the original's _Insert_n
#include <list>
#include <vector>
#include <utility>
#include "pool.h"

typedef std::pair<char const *const, unsigned int> Pair;
typedef std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<Pair> > > BucketIt;

template class std::vector<BucketIt, std::_Wrap_alloc<UTCPoolAllocator<4, BucketIt> > >;
