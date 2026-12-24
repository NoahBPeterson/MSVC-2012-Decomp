// build: ltcg
// @ 0x10168ae0 forced 0,2,4,7,8,9,21,22,3,10,15,17,19,20,16,18/1,5,6,11,12,13,14
// Library tree member from vect_dd.obj: _Tree<_Tmap_traits<tagDDSortedReferences *, std::pair<int, int>,
//     std::less<tagDDSortedReferences *>, UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >,
//     false> >::_Insert_at (insert next to a node and rebalance).
#define _Nil_obj g_103fa8fa
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

struct tagDDSortedReferences;

typedef std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > > DdMap;

template class std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > > >;

void InsertAt(DdMap &m, DdMap::iterator where, DdMap::value_type &v)
{
    m.insert(where, v);
}
