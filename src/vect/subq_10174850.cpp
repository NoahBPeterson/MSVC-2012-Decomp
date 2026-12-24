// build: ltcg
// @ 0x10174850 open 98% layout: byte-exact with `layout 0,2,4,7,8,3,9,21,22,10,15,17,19,20,5,6,11,16,12,14,18,13/1` forced once data/functions.csv lists the cold piece 102bf086:12 for this function too (tried with such a table). The link folded that piece with the one of 0x100cef40, and the table gives it to that function only, so the check sees a jump out of this one
// std::_Tree<std::_Tmap_traits<int, std::pair<Tuple *, Tuple *>, std::less<int>,
//     UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > >, false> >::_Insert_at
// from vect.obj, instantiated for pair<const int, pair<Tuple*,Tuple*>>& and a node pointer.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > > TuplePairMap;

// Insert through the template overload, which passes the value as an lvalue:
// that is the _Insert_nohint<...pair&...> and _Insert_at<...pair&...> instantiation
// the original has.
__declspec(noinline) void insert_pair(TuplePairMap &_Map, TuplePairMap::value_type &_Val)
    {
    _Map.insert(_Val);
    }
