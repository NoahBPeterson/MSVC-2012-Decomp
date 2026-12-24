// Library map member from wpautl.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;
typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> > WarningTree;

// @ 0x100f8520 forced 0,2,4,7,8,9,17,19,20,21,10,15,16,22,3/1,5,6,11,12,13,14,18
template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >;

template WarningTree::iterator WarningTree::_Insert_at<const WarningTree::value_type &, std::_Nil>(
    bool, std::_Tree_node<std::pair<tagMOD *const, WARNING_TABLE>, void *> *,
    const WarningTree::value_type &, std::_Nil);
