// Container members for the vectoriser's map and list types from vect.obj.
#include "vect.h"
#include <list>
#include <map>
#include "pool.h"

struct tagDDSortedReferences;

typedef std::pair<tagDDSortedReferences *, tagDDSortedReferences *> DDRefPair;
typedef std::list<DDRefPair, UTCPoolAllocator<33, DDRefPair> > DDRefList;

typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<int, TuplePair> IntTuplePair;
typedef std::map<int, TuplePair, std::less<int>,
                 UTCPoolAllocator<33, IntTuplePair> > IntTuplePairMap;

typedef std::pair<tagDDSortedReferences *, Coefficient *> DDRefCoeffPair;
typedef std::map<tagDDSortedReferences *, Coefficient *,
                 std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, DDRefCoeffPair> > DDRefCoeffMap;

// @ 0x10168ca0 forced frame align pad
// @ 0x10168dd0 forced frame align pad
// @ 0x10168d70 forced frame align pad
// @ 0x10168e30 forced frame align pad
template class std::list<DDRefPair, UTCPoolAllocator<33, DDRefPair> >;
template class std::map<int, TuplePair, std::less<int>,
                 UTCPoolAllocator<33, IntTuplePair> >;
template class std::map<tagDDSortedReferences *, Coefficient *,
                 std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, DDRefCoeffPair> >;
