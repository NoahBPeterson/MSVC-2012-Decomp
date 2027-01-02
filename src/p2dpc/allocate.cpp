// build: /O1
// Pool allocations of DPC helper objects.
#include <new>
#include <map>
#include "pool.h"

char *__fastcall getmem(unsigned pool, unsigned size);
typedef std::map<unsigned, unsigned, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, unsigned> > > NumberMap;
template<int Pool, class T> T *Allocate();
template<int Pool, class T> T *AllocateArray(unsigned);

class GroupSharedSymMap {
public:
    NumberMap *field_0;
    GroupSharedSymMap();
};

GroupSharedSymMap::GroupSharedSymMap() : field_0(0) {}

// @ 0x102268d0 exact
template<> GroupSharedSymMap *Allocate<0, GroupSharedSymMap>()
{
    GroupSharedSymMap *p = (GroupSharedSymMap *)getmem(0, 4);
    if (p) {
        p->field_0 = 0;
        p->field_0 = Allocate<0, NumberMap>();
    } else {
        p = 0;
    }
    return p;
}

inline void *__cdecl operator new[](unsigned size) { return getmem(8, size); }

// @ 0x10226920 forced frame align pad
template<> unsigned short *AllocateArray<8, unsigned short>(unsigned n)
{
    unsigned short *p = new unsigned short[n];
    return p;
}
