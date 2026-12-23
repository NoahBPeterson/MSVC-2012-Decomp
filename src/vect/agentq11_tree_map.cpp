// Tree members from vect.obj (the tuple-pair map).
#include <map>
#include <utility>
#include "pool.h"

class Tuple;

// @ 0x10174fa0 open 58% other: the original does not inline the std::less call in _Lbound, this STL does
template class std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
                        UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > >;

template class std::_Tree<std::_Tmap_traits<int, std::pair<Tuple *, Tuple *>, std::less<int>,
                                           UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > >,
                                           false> >;
