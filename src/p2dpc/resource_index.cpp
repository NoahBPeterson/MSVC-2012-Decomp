// build: ltcg /EHs-c-
// The last number of the ptrInfo record that a map holds for a key.
#include <map>
#include "pool.h"

struct ptrInfo { int v[9]; };
typedef std::map<unsigned int, ptrInfo, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > > ptrInfoMap;

// @ 0x10234300 open
extern "C" int sub_10234300(unsigned int key, ptrInfoMap *infos)
{
    ptrInfoMap::iterator it = infos->find(key);
    return it->second.v[8];
}
