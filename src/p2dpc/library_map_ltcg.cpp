// build: ltcg
// Library map template members from p2dpc.obj.
#include <map>
#include "pool.h"

struct ptrInfo { int v[9]; };

template class std::map<unsigned int, ptrInfo, std::less<unsigned int>, UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > >;

// @ 0x10228330 exact
// @ 0x1023acd0 exact
