// Library container member from typeSysInterface.obj.
#include <list>
#include "pool.h"

struct tagRICHTYPE;
typedef std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> > RichtypeList;

// Only the member that exists in the original is instantiated.
// @ 0x1018e530 open 84% frame: 4 bytes of stack padding; the original keeps the stack 8-aligned before its calls
template void RichtypeList::_Insert<tagRICHTYPE *const &>(RichtypeList::_Unchecked_const_iterator,
    tagRICHTYPE *const &);
