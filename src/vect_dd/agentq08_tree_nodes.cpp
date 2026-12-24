// build: ltcg
// Library tree node members from vect_dd.obj.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;
struct tagDDSortedReferences;

// @ 0x10168cc0 forced frame align pad
typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<tagDDSortedReferences *, std::pair<int, int> > SortedPair;

typedef std::_Tree_node<std::pair<const int, TuplePair>, void *> TupleNode;
// This pool allocation remains a call even when the allocator and node count are known.
template<> __declspec(noinline) TupleNode *UTCPoolAllocator<33, TupleNode>::allocate(size_t n) const
{
    return (TupleNode *)getmem(33, n * sizeof(TupleNode));
}

template class std::map<int, TuplePair, std::less<int>, UTCPoolAllocator<33, std::pair<int, TuplePair> > >;
template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>, UTCPoolAllocator<33, SortedPair> >;
