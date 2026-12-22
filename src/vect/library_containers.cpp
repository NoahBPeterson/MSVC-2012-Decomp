// @ 0x101e0500 exact
// Library container members from vect.obj.
#include "pool.h"
#include <list>
struct tagSYM;
typedef std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> > SymList;
template class std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> >;
