// build: /EHs-c-
// Library unordered_map members from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>

// The hash table constructor: the list and the bucket array of 8, with the maximum load factor 1.
// @ 0x1012e110 open 93% inline: _List_alloc's constructor is inlined here, the original calls it
template class std::unordered_multimap<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > >;

// @ 0x1012e2b0 open 93% inline: _List_alloc's constructor is inlined here, the original calls it
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > >;

// @ 0x1012ea90 open 93% inline: _List_alloc's constructor is inlined here, the original calls it
template class std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > >;
