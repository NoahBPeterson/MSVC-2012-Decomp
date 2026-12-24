// @ 0x101a8910 forced 0,2,3,9,21,22,4,5,6,7,8,10,11,12,14,20,16,13,15,17,18,19/1
// Library map member from vect_dd.obj: _Tree::_Insert_at for the
// pair<unsigned long, __int64> -> Tuple * map.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

template class std::map<std::pair<unsigned long, __int64>, Tuple *,
    std::less<std::pair<unsigned long, __int64> >,
    UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> > >;
