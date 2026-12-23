// @ 0x1012ecb0 exact
// @ 0x1012ee00 exact
// @ 0x1012ef20 exact
// @ 0x1012f050 exact
// @ 0x1012f080 exact
// @ 0x101e7030 exact
// @ 0x1012eac0 exact
// @ 0x1012eaf0 exact
// @ 0x10135630 exact
// @ 0x10135660 exact
// @ 0x10135d90 exact
// @ 0x10135ec0 exact
// @ 0x10191600 exact
// @ 0x10191630 exact
// @ 0x101af5f0 exact
// @ 0x101af620 exact
// Library unordered_map members from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>
#include <utility>
struct tagRICHTYPE;
struct tagMOD;
struct tagSYMBOL;
namespace TypeSystem { class PdbTRP; }
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > Uu35;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > > Uu37;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;
typedef std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > Upl36;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > Uric35;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > Uric37;
typedef std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>, std::equal_to<unsigned short *>, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > Updb37;
typedef std::unordered_multimap<unsigned long, std::pair<tagMOD *, tagSYMBOL *>, std::hash<unsigned long>, std::equal_to<unsigned long>, UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > > Mmod34;
typedef std::unordered_multimap<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > > Muu37;
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > >;
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > >;
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > >;
template class std::unordered_multimap<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > >;
template class std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > >;
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > >;
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > >;
template class std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>, std::equal_to<unsigned short *>, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > >;
template class std::unordered_multimap<unsigned long, std::pair<tagMOD *, tagSYMBOL *>, std::hash<unsigned long>, std::equal_to<unsigned long>, UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > >;
