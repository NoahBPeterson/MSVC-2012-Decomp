// build: ltcg
// @ 0x10168aa0 open 95% frame: 4-byte pad, needs frame:align=pad
// @ 0x10168df0 open 93% frame: 4-byte pad, needs frame:align=pad
// @ 0x10168e60 open 91% frame: 4-byte pad, needs frame:align=pad
// Library map members from vect_dd.obj: two inserts of a pair by rvalue, and the node maker of the first map.
// The insert templates belong to std::_Tree, the base of std::map, so they are named through it.
#include "pool.h"
#include <map>
#include <utility>

struct tagDDSortedReferences;
struct Coefficient;

typedef std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
                                    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> >, false> >
    DdSymTree;
typedef std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
                                    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >,
                                    false> >
    DdRangeTree;

template class std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
                        UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, Coefficient *> > >;

template DdSymTree::_Pairib DdSymTree::insert<std::pair<tagDDSortedReferences *, Coefficient *> >(
    std::pair<tagDDSortedReferences *, Coefficient *> &&);
template DdRangeTree::_Pairib DdRangeTree::insert<std::pair<tagDDSortedReferences *, std::pair<int, int> > >(
    std::pair<tagDDSortedReferences *, std::pair<int, int> > &&);
