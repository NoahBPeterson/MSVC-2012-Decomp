// Library tree members from globopt.obj.
#include "pool.h"
#include <map>
#include <utility>
struct tagBV;

typedef std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;
template class std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;

// @ 0x1019b260 exact
// @ 0x101c3110 exact
