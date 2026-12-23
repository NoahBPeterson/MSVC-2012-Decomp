// Library container members from dbg.obj.
#include "pool.h"
#include <map>
#include <vector>

struct tagSYMBOL;

// @ 0x101be580 exact
// @ 0x101be630 exact
// @ 0x1018c780 exact
// @ 0x101be090 exact
template class std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >;
template class std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >, UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >;
template class std::map<tagSYMBOL *, std::pair<unsigned long, unsigned long>, std::less<tagSYMBOL *>, UTCPoolAllocator<4, std::pair<tagSYMBOL *, std::pair<unsigned long, unsigned long> > > >;
