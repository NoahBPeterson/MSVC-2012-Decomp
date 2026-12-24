// @ 0x101af3f0 forced 0,1,2,3,5,7,9,10,15,4,6,8/11,12,13,14
// Library hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
//     std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
//     UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> >::rehash(unsigned int).
#include <unordered_map>
#include "pool.h"

namespace TypeSystem { class PdbTRP; }

typedef std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
    std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> > PdbHash;

template void PdbHash::rehash(unsigned int);
