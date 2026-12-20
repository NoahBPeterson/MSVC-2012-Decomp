// build: /Ob1 /EHs-c- /Oy
#include "pool.h"
#include <map>

struct tagBV;
struct tagSBVNEXTPOS { int fields[3]; };
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);

struct RefLifetimeInfo {
    char field_0[0x18];
    bool failed, merged;
    char field_1a[2];
    int hasLinks;
    tagBV *links;
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

// Only the lifetimes matter here: in the original they are the first member of the base class.
class RefCountingOpt {
    LifetimeMap lifetimes;
    bool LifetimeIsMerged(int id, tagBV *visited);
};

// @ 0x101a2f10 open 92% regalloc: the original shares one SbvNextEx call between loop entry and loop-back (we duplicate it) and keeps this/id/info in ebx/edi/esi; here this and id spill
bool RefCountingOpt::LifetimeIsMerged(int id, tagBV *visited)
{
    int key = id;
    RefLifetimeInfo *info = lifetimes[key];
    if (info->merged)
        return true;
    if (info->failed)
        return false;
    if (SbvTestAndSetBit(visited, id) || !info->hasLinks)
        return false;
    __declspec(align(8)) tagSBVNEXTPOS pos;   // the original keeps the iterator 8-byte aligned (and esp, -8)
    tagBV *bv = info->links;
    if (bv) {
        unsigned long i;
        for (; (i = SbvNextEx(bv, &pos)) != -1; bv = 0) {
            if (!LifetimeIsMerged(i, visited)) {
                info->failed = true;
                return false;
            }
        }
    }
    info->merged = true;
    return true;
}
