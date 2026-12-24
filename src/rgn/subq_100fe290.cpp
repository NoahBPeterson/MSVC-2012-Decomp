// @ 0x100fe290 forced 0,2,3,9,21,22,1/4,5,6,7,8,10,11,12,13,14,15,17,18,19,20,16
// std::_Tree<std::_Tset_traits<tagLOCBLK *, std::less<tagLOCBLK *>,
//     UTCPoolAllocator<0, tagLOCBLK *>, false> >::_Insert_at from rgn.obj (the red-black insert fixup).
#include "pool.h"
#include <set>
#include <utility>

struct tagLOCBLK;

typedef std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > LocBlkSet;

template class std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> >;
