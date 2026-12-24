// build: ltcg
// @ 0x100cef40 forced 0,2,4,7,8,9,16,20,21,10,15,17,19,22,5,6,3,11,12,13,14,18/1
// Library map members from globopt.obj: bit vectors by symbol number.
#include "pool.h"
#include <map>

struct tagSBV;
struct tagBV {
    tagSBV *head;
};

typedef std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;
template class std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;

void BvMapInsert(BvMap &map, const BvMap::value_type &value)
{
    map.insert(value);
}
