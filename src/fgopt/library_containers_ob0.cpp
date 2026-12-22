// build: ltcg /Ob0
// @ 0x101669f0 forced 0,2,1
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
