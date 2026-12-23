// Library tree members from fgopt.obj.
#include "pool.h"
#include <map>
#include <utility>
#include <vector>

class Tuple;
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
typedef std::map<Tuple *, TupleVector, std::less<Tuple *>,
    UTCPoolAllocator<8, std::pair<Tuple *, TupleVector> > > TupleMap;

// The tree's _Buynode for pair<Tuple *, TupleVector> is instantiated through a use like this one.
// @ 0x10166e90 open 87% inline: pair converting constructor inlined here, a call in the original
void addTupleVector(TupleMap &map, Tuple *key, TupleVector &&value)
{
    map.insert(std::pair<Tuple *, TupleVector>(key, std::move(value)));
}
