// build: ltcg
// Library tree member from vect.obj.
#include "pool.h"
#include <map>

class Tuple;

typedef std::pair<const int, std::pair<Tuple *, Tuple *> > TuplePair;
typedef std::_Tree_node<TuplePair, void *> TupleNode;

// A map from an id to a pair of tuples, kept in pool 33.
typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > > TuplePairMap;

// The head node of an empty tree.
// @ 0x10168d00 forced frame align pad
// This pool allocation remains a call even when the allocator and node count are known.
template<> __declspec(noinline) TupleNode *UTCPoolAllocator<33, TupleNode>::allocate(size_t n) const
{
    return (TupleNode *)getmem(33, n * sizeof(TupleNode));
}

template class std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > >;
