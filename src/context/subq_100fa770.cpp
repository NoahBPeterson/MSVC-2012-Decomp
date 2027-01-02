// Library tree member from context.obj: std::_Tree<...>::clear() of the tagMOD -> WARNING_TABLE map.
#include "pool.h"
#include <map>
#include "warningtable.h"

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;
typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, ModWarning>, false> > WarningTree;

// The original keeps the _Erase call: its body is not visible to c2 here (declared, defined elsewhere).
template <>
void WarningTree::_Erase(WarningTree::_Nodeptr);

// @ 0x100fa770 exact
template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> >;
