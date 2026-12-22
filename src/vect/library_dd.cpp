// Container members from vect.obj whose base constructors are emitted by constructing them.
#include "pool.h"
#include <list>
#include <utility>

struct tagDDSortedReferences;

typedef std::pair<tagDDSortedReferences *, tagDDSortedReferences *> DDRefPair;
typedef std::list<DDRefPair, UTCPoolAllocator<33, DDRefPair> > DDRefList;

void ConstructDDRefList(DDRefList *list)
{
    new (list) DDRefList();
}

// @ 0x10168d90 forced 0,1,3,4,5,6,7,2
