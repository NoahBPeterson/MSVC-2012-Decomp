// Map from tagSYMBOL to a vector of offsets, from dbg.obj.
#include <map>
#include <vector>
#include "pool.h"

struct tagSYMBOL;
typedef std::vector<unsigned long, std::allocator<unsigned long> > SymVec;
typedef std::map<tagSYMBOL *, SymVec, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymVec> > > SymMap;

typedef std::_Tmap_traits<tagSYMBOL *, SymVec, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymVec> >, false> SymTraits;
typedef std::_Tree<SymTraits> SymTree;

// The original keeps the node destroyer out of line.
template <> __declspec(noinline) void SymTree::_Destroy_if_not_nil(SymTree::_Nodeptr);

// @ 0x101be1b0 forced reg __Node$1 edi; reg _this$1 ebx
template class std::map<tagSYMBOL *, SymVec, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymVec> > >;
