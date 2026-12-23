// Library container member from typeSysBuild.obj.
#include <list>
#include <utility>
#include "pool.h"

namespace TypeSystem { class PdbTRP; }
typedef std::pair<unsigned short *const, TypeSystem::PdbTRP *> PdbPair;
typedef std::list<PdbPair, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > PdbList;

// The whole list class cannot be instantiated (the pair key has no assignment), only the member the original has.
// @ 0x101af750 open 84% frame: 4 bytes of stack padding; the original keeps the stack 8-aligned before its calls
template void PdbList::_Insert<PdbPair>(PdbList::_Unchecked_const_iterator, PdbPair &&);
