// Library list node members from typeSysBuild.obj.
#include "pool.h"
#include <list>
#include <utility>

struct tagRICHTYPE;
namespace TypeSystem { class PdbTRP; }

// @ 0x10135840 forced 0,1,3,4,5,6,7,2
// @ 0x101af7c0 forced 0,1,3,4,5,6,7,2

typedef std::pair<unsigned int const, tagRICHTYPE *> RichPair;
typedef std::pair<unsigned short *const, TypeSystem::PdbTRP *> PdbPair;

// The list of a map's elements, whose pair is not assignable, so only the node allocator is instantiated.
template class std::_List_alloc<false, std::_List_base_types<RichPair, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > >;
template class std::_List_alloc<false, std::_List_base_types<PdbPair, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > >;
