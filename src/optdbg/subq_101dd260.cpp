// @ 0x101dd260 open 86% regalloc: this kept in memory and a separate _Pairib temp slot in the original; _Umove/_Orphan_all/_Xlen stay calls there
// Library vector member (the bucket vector of the optdbg hash map) from optdbg.obj.
// build: /D_HAS_EXCEPTIONS=0
#include "pool.h"
#include <vector>
#include <list>
#include <unordered_map>
#include <utility>

struct tagBV;

typedef std::pair<std::pair<unsigned long, unsigned long> const, tagBV *> BvEntry;
typedef std::_List_simple_types<BvEntry> BvSimpleTypes;
typedef std::_List_val<BvSimpleTypes> BvListVal;
typedef std::_List_unchecked_iterator<BvListVal> BvBucketIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<9, BvBucketIter> > BvBucketAlloc;

namespace std {

// Keep the helpers as calls, as the original does.
template<> __declspec(noinline) BvBucketIter *vector<BvBucketIter, BvBucketAlloc>::_Ufill(
    BvBucketIter *, unsigned, const BvBucketIter *);
template<> __declspec(noinline) void _Fill<BvBucketIter *, BvBucketIter>(
    BvBucketIter *, BvBucketIter *, const BvBucketIter &);

}

template class std::vector<BvBucketIter, BvBucketAlloc>;