// build: /D_HAS_EXCEPTIONS=0
// @ 0x1018aa80 open 90% inline: c2force keeps the _List_alloc constructor out of line, but the allocator temporary then sits in the frame where the original has it in the argument slot
// std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >: its copy constructor is a member of this
// instantiation (the pool allocator and the node type decide its code).
#include "call_types.h"
#include "pool.h"

// The original kept the base constructor and insert() calls out of line.
#pragma inline_depth(0)
#include <list>
template class std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >;
#pragma inline_depth()
