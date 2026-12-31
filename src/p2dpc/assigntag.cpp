// build: /GS
// @ 0x10228900 exact
// @ 0x102286d0 exact
#include "symbol.h"
#include "pool.h"
#include <map>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void Use(unsigned *);

struct ptrInfo {
    struct Range { char bytes[0x10]; Range() {} } ranges[2];    // the constructor makes it a buffer for /GS
    tagSYM *sym;
    ptrInfo() {}
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagMap;

class PointsToAnalysis {
    char pad[0xc];
    TagMap *tags;
    unsigned lastTag;
    void AssignTagToSym(tagSYM *);
};

// @ 0x1022c160 forced frame align pad
void PointsToAnalysis::AssignTagToSym(tagSYM *sym)
{
    unsigned tag = ++lastTag;
    sym->flags_50 |= 8;
    sym->tag = tag;
    ptrInfo info;
    info.sym = sym;
    std::pair<unsigned, ptrInfo> entry;
    entry.first = tag;
    unsigned key = tag;                     // the original stores the tag a second time and never reads it
    entry.second = info;
    tags->insert(std::move(entry));
    _ReadWriteBarrier();                    // with an address taken, this keeps that store
    if (0)
        Use(&key);
}
