// Library container members from ecg.obj.
#include <list>
#include "pool.h"

// Stand-in for the compiler's WorkItem: this container member depends only on its size (8 bytes).
struct WorkItem { unsigned long field_0, field_4; };

// The node maker of std::list<WorkItem, UTCPoolAllocator<41, WorkItem> >, instantiated on its own.
// @ 0x100fcc00 forced 0,2,3,4,5,6,7,1
template class std::_List_alloc<false, std::_List_base_types<WorkItem, UTCPoolAllocator<41, WorkItem> > >;
