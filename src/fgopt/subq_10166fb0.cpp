// build: ltcg
// @ 0x10166fb0 forced 0,1,2,4,5,6,7,3
// Library map members from fgopt.obj.
#define _HAS_EXCEPTIONS 0
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>

struct DtorMapSorter {
    __declspec(noinline) bool operator()(Tuple *a, Tuple *b) const
    {	// compare the tuple positions
        return (unsigned short)a->field_24 < (unsigned short)b->field_24;
    }
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
