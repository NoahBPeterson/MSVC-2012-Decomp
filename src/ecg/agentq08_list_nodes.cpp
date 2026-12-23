// Library list node member from ecg.obj.
#include "pool.h"
#include <list>

class Tuple;

// @ 0x1018aad0 forced 0,1,3,4,5,6,7,2
template class std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >;
