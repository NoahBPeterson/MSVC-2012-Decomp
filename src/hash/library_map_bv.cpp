// @ 0x100ced60 forced frame align pad
// Library map members from hash.obj.
#include "pool.h"
#include <map>

struct tagBV;
typedef std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;
template class std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
