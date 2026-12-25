// build: ltcg /EHs-c-
// The last number of the ptrInfo record that a map holds for a key.
#include <map>
#include "pool.h"

struct ptrInfo { int v[9]; };
typedef std::map<unsigned int, ptrInfo, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > > ptrInfoMap;

// Only ever called inside an assertion, as in genmemoryop.cpp: it is what makes the compiler store the iterator
// that the assertion looks at, which the original stores too and never reads. The assertion itself is a guess.
bool IsEnd(const ptrInfoMap *, const ptrInfoMap::const_iterator &);

// @ 0x10234300 exact
extern "C" int sub_10234300(unsigned int key, ptrInfoMap *infos)
{
    ptrInfoMap::const_iterator it = infos->find(key);
    __assume(!IsEnd(infos, it));
    return it->second.v[8];
}
