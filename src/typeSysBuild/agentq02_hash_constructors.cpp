// build: /EHs-c-
// Library _Hash constructors from typeSysBuild.obj. The original has no exception frame here, and keeps the
// _List_alloc constructor out of line.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagRICHTYPE;
struct tagMOD;
struct tagSYMBOL;
namespace TypeSystem {
class PdbTRP;
}

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > Uric35;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > Uric37;
typedef std::unordered_multimap<unsigned long, std::pair<tagMOD *, tagSYMBOL *>, std::hash<unsigned long>,
    std::equal_to<unsigned long>,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > > Mmod34;
typedef std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *>,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > Updb37;

// @ 0x1012ee60 open 93% inline: _List_alloc constructor inlined here, a call in the original
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > >;

// @ 0x10135550 open 93% inline: _List_alloc constructor inlined here, a call in the original
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > >;

// @ 0x10135f10 open 93% inline: _List_alloc constructor inlined here, a call in the original
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > >;

// @ 0x101915d0 open 93% inline: _List_alloc constructor inlined here, a call in the original
template class std::unordered_multimap<unsigned long, std::pair<tagMOD *, tagSYMBOL *>, std::hash<unsigned long>,
    std::equal_to<unsigned long>,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > >;

// @ 0x101af330 open 93% inline: _List_alloc constructor inlined here, a call in the original
template class std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *>,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > >;
