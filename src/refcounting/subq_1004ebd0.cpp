// Library map member from refcounting.obj.
#include "pool.h"
#include <map>
#include <utility>

struct RefLifetimeInfo;

typedef std::map<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > > RefLifeMap;
typedef std::_Tree<std::_Tmap_traits<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> >, false> > RefLifeTree;
typedef std::_Tree_node<std::pair<int const, RefLifetimeInfo *>, void *> RefLifeNode;

// @ 0x1004ebd0 forced 0,2,4,7,8,9,21,10,15,17,19,20,22,16,3,18/1,5,6,11,12,13,14
template RefLifeTree::iterator RefLifeTree::_Insert_at<RefLifeTree::value_type &, RefLifeNode *>(
    bool, RefLifeNode *, RefLifeTree::value_type &, RefLifeNode *);
