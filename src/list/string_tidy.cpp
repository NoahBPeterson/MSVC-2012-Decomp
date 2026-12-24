// The lister's string gives its buffer back to the C heap: std::basic_string<char, ..., UTCPoolAllocator<48, char> >::_Tidy.
// build: ltcg
#include <stdlib.h>
#include <string>
#include "pool.h"

// Pool 48 is the heap (its allocate calls p2malloc, see subq_101d0cb0.cpp): unlike the other pools, its blocks are freed.
template <> inline void UTCPoolAllocator<48, char>::deallocate(char *p, size_t) const { free(p); }

// @ 0x101d0ec0 exact
template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >;
