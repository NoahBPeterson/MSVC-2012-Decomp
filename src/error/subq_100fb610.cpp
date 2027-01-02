// build: ltcg
// @ 0x100fb610 exact
// Library tree member from error.obj.
#include "pool.h"
#include <map>
#include <utility>
#include "warningtable.h"

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;
typedef std::_Tree_node<std::pair<tagMOD *const, WARNING_TABLE>, void *> ModNode;

template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> >;
template ModNode *std::_Tree_buy<std::pair<tagMOD *const, WARNING_TABLE>,
    UTCPoolAllocator<48, ModWarning> >::_Buynode<ModWarning>(ModWarning &&);
