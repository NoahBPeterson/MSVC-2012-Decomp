// Library map member from error.obj.
// build: ltcg
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <xmemory>

// "map/set<T> too long": the original's merged string, named by its address.
extern const char g_1002793c[];

#define _Xlength_error(x) _Xlength_error((const char *)g_1002793c)
#include <map>
#undef _Xlength_error
#include <stdlib.h>
#include <utility>

extern const char g_1002793c[] = "map/set<T> too long";

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;
typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> > WarningTree;
typedef std::_Tree_node<std::pair<tagMOD *const, WARNING_TABLE>, void *> WarningNode;

// Pool 48 is the ordinary heap: its nodes are freed one by one.
template<>
inline void UTCPoolAllocator<48, WarningNode>::deallocate(WarningNode *node, size_type) const
{
    free(node);
}

// @ 0x10093f70 forced 0,2,3,9,21,22,10,15,17,19,11,16,20,4,7,8,5,6,18,12,13,14/1
template WarningTree::iterator WarningTree::_Insert_at<WarningTree::value_type &, WarningNode *>(
    bool, WarningNode *, WarningTree::value_type &, WarningNode *);
