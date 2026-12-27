// build: ltcg /EHs-c-
// The symbol of the resource that a map holds for a tag.
#include <map>
#include "pool.h"

struct tagSYM;
struct ptrInfo { int field_0[8]; tagSYM *sym; };
typedef std::map<unsigned int, ptrInfo, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > > ptrInfoMap;

// Only ever called inside an assertion, as in genmemoryop.cpp: it is what makes the compiler store the iterator
// that the assertion looks at, which the original stores too and never reads. The assertion itself is a guess.
bool IsEnd(const ptrInfoMap *, const ptrInfoMap::const_iterator &);

// @ 0x10234300 exact
tagSYM *sub_10234300(unsigned int key, ptrInfoMap *infos)
{
    ptrInfoMap::const_iterator it = infos->find(key);
    __assume(!IsEnd(infos, it));
    return it->second.sym;
}
