// build: /Zc:wchar_t-
// Library list node member from vect_diagnostic.obj.
#include "pool.h"
#include <list>

// @ 0x10164e50 forced 0,1,3,4,5,6,7,2
template class std::list<wchar_t *, UTCPoolAllocator<33, wchar_t *> >;
