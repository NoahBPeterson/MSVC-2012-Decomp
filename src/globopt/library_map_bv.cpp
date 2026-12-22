// @ 0x1019b260 exact
// @ 0x101c3110 exact
// @ 0x100cf110 forced 0,2,4,6,7,1,3,5
// @ 0x101a0f60 forced 0,2,4,5,7,6,1,3
// @ 0x101c37b0 forced frame align pad
// Library map members from globopt.obj.
#include "pool.h"
#include <map>

struct tagBV;
typedef std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;
template class std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
template class std::_Tree_val<std::_Tree_simple_types<unsigned long> >;
