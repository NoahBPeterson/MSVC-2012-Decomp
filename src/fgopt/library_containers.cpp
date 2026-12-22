// @ 0x10166a10 exact
// @ 0x10166aa0 exact
// @ 0x101c23c0 exact
// @ 0x10166ec0 exact
// @ 0x10166ee0 exact
// Library map and vector members from fgopt.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter { bool operator()(Tuple *, Tuple *) const; };
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
template class std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >;
