// @ 0x100fe330 exact
// Library tree members from rgn.obj.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public name, so it is spelled with the
// address of the original's byte (0x103fa94d), which is what the comparison knows it by.
#define _Nil_obj g_103fa94d
// build: ltcg
#include "pool.h"
#include <set>

struct tagLOCBLK;
template class std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> >;
