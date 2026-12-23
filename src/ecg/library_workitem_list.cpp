// Library list member from ecg.obj.
#include "pool.h"
#include <list>

struct WorkItem { int a, b; };
inline bool operator==(const WorkItem &, const WorkItem &) { return false; }
inline bool operator<(const WorkItem &, const WorkItem &) { return false; }

// @ 0x100fcbb0 exact
template class std::list<WorkItem, UTCPoolAllocator<41, WorkItem> >;
