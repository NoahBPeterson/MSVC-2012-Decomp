// @ 0x101b21d0 forced frame align pad
// std::_Tree_buy<std::pair<const _GUID, tagMOD *>, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >
// from dbg.obj: allocates a tree node and points its three link fields at the head.
#include "guid.h"
#include "pool.h"
#include <map>

struct tagMOD;

template class std::_Tree_buy<std::pair<const _GUID, tagMOD *>,
                             UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >;
