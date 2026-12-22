// Library map template members from p2dpc.obj.
#include <map>
#include "pool.h"

struct ptrInfo { int v[9]; };

template class std::map<unsigned int, ptrInfo, std::less<unsigned int>, UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > >;
template class std::map<unsigned int, unsigned int, std::less<unsigned int>, UTCPoolAllocator<0, std::pair<unsigned int, unsigned int> > >;

// @ 0x10229930 forced frame align pad
// @ 0x10229950 forced frame align pad
// @ 0x10238860 forced frame align pad
// @ 0x102388d0 forced frame align pad
