// @ 0x1004dab0 exact
// @ 0x1004e910 exact
// @ 0x1004ee40 exact
// @ 0x1004e930 exact
// @ 0x1004ede0 exact
// @ 0x1004ee10 exact
// @ 0x1004edb0 forced 0,1,2,3,5,6,4
// @ 0x1004ee70 forced frame align pad
// Library tree members from refcounting.obj.
#include "pool.h"
#include <map>

struct RefLifetimeInfo { char field_0[0x24]; };
template class std::map<int, RefLifetimeInfo *, std::less<int>, UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > >;
