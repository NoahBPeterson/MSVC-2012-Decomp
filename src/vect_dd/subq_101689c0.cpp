// @ 0x101689c0 forced 0,2,4,7,8,9,21,22,3,10,15,17,19,20,16,18/1,5,6,11,12,13,14
// std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
//     UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> >, false> >::_Insert_at
// from vect_dd.obj (the red-black insert fixup).
#include "pool.h"
#include <map>
#include <utility>

struct tagDDSortedReferences;
struct Coefficient;

typedef std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > > CoefficientMap;

template class std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > >;
