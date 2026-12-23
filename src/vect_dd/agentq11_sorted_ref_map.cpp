// Tree members from vect_dd.obj (the sorted-reference map).
#include <map>
#include <utility>
#include "pool.h"

struct tagDDSortedReferences;

// @ 0x10168980 open 58% other: the original does not inline the std::less call in _Lbound, this STL does
template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
                        UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > >;

template class std::_Tree<std::_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>,
                                           std::less<tagDDSortedReferences *>,
                                           UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >,
                                           false> >;
