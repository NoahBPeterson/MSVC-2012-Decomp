// build: ltcg
// @ 0x101dd260 forced 0,1,2,3,4,5,6,7,8; lines docs/forced/101dd260.txt
// std::vector<std::_List_unchecked_iterator<...> >::_Insert_n from optdbg.obj: the bucket vector of the unordered_map
// from a pair of addresses to a bit vector.
#define _HAS_EXCEPTIONS 0      // no try block in the original's _Insert_n
#include "pool.h"
#include <vector>
#include <list>
#include <utility>

struct tagBV;

typedef std::pair<std::pair<unsigned long, unsigned long> const, tagBV *> BvEntry;
typedef std::_List_simple_types<BvEntry> BvSimpleTypes;
typedef std::_List_val<BvSimpleTypes> BvListVal;
typedef std::_List_unchecked_iterator<BvListVal> BvBucketIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<9, BvBucketIter> > BvBucketAlloc;

template class std::vector<BvBucketIter, BvBucketAlloc>;
