// Library tree member from vect.obj.
#include "pool.h"
#include <map>

class Tuple;

typedef std::pair<const int, std::pair<Tuple *, Tuple *> > TuplePair;
typedef std::_Tree_node<TuplePair, void *> TupleNode;

// The original keeps the node allocation out of line, so this one copy of the allocator's
// allocate is not inlined into its callers.
template <>
__declspec(noinline) TupleNode *UTCPoolAllocator<33, TupleNode>::allocate(size_type n) const
{
    return (pointer)getmem(33, n * sizeof(value_type));
}

// A map from an id to a pair of tuples, kept in pool 33.
typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > > TuplePairMap;

// The head node of an empty tree.
// @ 0x10168d00 open 94% frame: the original has no frame pointer, ours keeps one for the allocator temporary
template class std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > >;
