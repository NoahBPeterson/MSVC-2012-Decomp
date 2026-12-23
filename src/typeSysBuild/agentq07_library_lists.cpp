// Library container members from typeSysBuild.obj.
#include <list>
#include <utility>
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;

// @ 0x1012ff40 forced 0,2,3,4,5,6,7,1
template class std::_List_alloc<false, std::_List_base_types<std::pair<const unsigned int, std::pair<int, long> >,
    UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > >;

// @ 0x10130c00 forced 0,2,3,4,5,6,7,1
template class std::_List_alloc<false, std::_List_base_types<std::pair<const unsigned int, unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > > >;

// @ 0x10133c20 forced 0,2,3,4,5,6,7,1
template class std::_List_alloc<false, std::_List_base_types<std::pair<const unsigned int, unsigned int>,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > >;

// @ 0x10134140 forced 0,2,3,4,5,6,7,1
template class std::_List_alloc<false, std::_List_base_types<
    std::pair<const unsigned long, std::pair<tagMOD *, tagSYMBOL *> >,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > > >;
