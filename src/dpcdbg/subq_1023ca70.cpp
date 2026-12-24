// std::map insertion at a known place (_Insert_at) for the LocalSymInfo map from dpcdbg.obj.
#include <map>
#include "pool.h"

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *left, const unsigned char *right);
};
struct LocalSymInfo {
    unsigned field_0;
    void *ranges[3];
};

typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymMap;
typedef std::_Tree<std::_Tmap_traits<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> >, false> > LocalSymTree;

// The original keeps the node destroyer out of line.
template <> __declspec(noinline) void LocalSymTree::_Destroy_if_not_nil(LocalSymTree::_Nodeptr);

// @ 0x1023ca70 forced reg __Node$1 edi; reg _this$1 ebx
template class std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
    UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > >;
