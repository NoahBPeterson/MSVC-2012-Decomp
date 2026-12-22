// build: ltcg
// @ 0x101c28a0 forced lines docs/forced/101c28a0.txt
// Library map erase member from fgopt.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter { bool operator()(Tuple *, Tuple *) const; };
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
