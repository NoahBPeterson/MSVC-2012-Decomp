// Library tree node members from vect_dd.obj.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;
struct tagDDSortedReferences;

// @ 0x10168cc0 open 88% inline: the original keeps UTCPoolAllocator<...>::allocate out of line (a profile decision);
// forcing inline:...=no makes the call but gives 57 bytes with a different frame
typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<tagDDSortedReferences *, std::pair<int, int> > SortedPair;

template class std::map<int, TuplePair, std::less<int>, UTCPoolAllocator<33, std::pair<int, TuplePair> > >;
template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>, UTCPoolAllocator<33, SortedPair> >;
