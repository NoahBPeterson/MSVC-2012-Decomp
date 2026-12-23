// Library list node members from typeSysInterface.obj.
#include "pool.h"
#include <list>

struct tagRICHTYPE;
struct tagCALLGRAPHNODE;

// @ 0x1018e5a0 forced 0,2,3,4,5,6,7,1
template class std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> >;
template class std::list<tagCALLGRAPHNODE *, UTCPoolAllocator<8, tagCALLGRAPHNODE *> >;
