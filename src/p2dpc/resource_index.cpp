// build: ltcg /EHs-c-
// The last number of the ptrInfo record that a map holds for a key.
#include <map>
#include "pool.h"

struct ptrInfo { int v[9]; };
typedef std::map<unsigned int, ptrInfo, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, ptrInfo> > > ptrInfoMap;

typedef std::remove_reference<decltype(*ptrInfoMap::iterator()._Ptr)>::type Node;

// @ 0x10234300 forced csplit _kept
extern "C" int sub_10234300(unsigned int key, ptrInfoMap *infos)
{
    // The original also stores the found node in a stack slot that nothing reads: hence the volatile copy.
    Node *found = infos->find(key)._Ptr;
    Node *volatile kept = found;
    return found->_Myval.second.v[8];
}
