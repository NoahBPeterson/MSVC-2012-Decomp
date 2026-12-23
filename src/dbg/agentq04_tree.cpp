// @ 0x100f8a10 forced frame align pad
// @ 0x100f8a60 forced frame align pad
// @ 0x100f8b90 forced frame align pad
// Tree members the compiler uses from dbg.obj: the head node of a map/set allocated
// through the pool allocator.
#include "pool.h"
#include <map>
#include <set>
#include <vector>

struct tagMOD;
struct tagSYMBOL;

typedef std::vector<unsigned long> SymbolOffsets;
typedef std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolOffsets> > > SymbolOffsetsMap;
typedef std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
                 UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > > ModFlagMap;

template class std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
                        UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolOffsets> > >;
template class std::set<unsigned long, std::less<unsigned long>, UTCPoolAllocator<4, unsigned long> >;
template class std::map<tagMOD *, unsigned long, std::less<tagMOD *>,
                        UTCPoolAllocator<4, std::pair<tagMOD *, unsigned long> > >;
