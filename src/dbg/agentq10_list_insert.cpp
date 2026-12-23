// Library container member from dbg.obj.
#include <list>
#include <utility>
#include "pool.h"

typedef std::pair<const char *const, unsigned int> Pair;
typedef std::list<Pair, UTCPoolAllocator<4, std::pair<const char *, unsigned int> > > PairList;

// The whole list class cannot be instantiated (the pair key has no assignment), only the member the original has.
// @ 0x1018d4a0 open 84% frame: 4 bytes of stack padding; the original keeps the stack 8-aligned before its calls
template void PairList::_Insert<Pair>(PairList::_Unchecked_const_iterator, Pair &&);
