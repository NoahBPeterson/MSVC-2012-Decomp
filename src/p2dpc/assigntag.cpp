// build: /GS
// @ 0x10228900 exact
// @ 0x102286d0 exact
#include "pool.h"
#include <map>

struct tagSYM {
    char pad[0x38];
    unsigned tag;
    char field_3c[0x14];
    unsigned char flags;
};
struct ptrInfo {
    char fields[0x20];
    tagSYM *sym;
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagMap;

class PointsToAnalysis {
    char pad[0xc];
    TagMap *tags;
    unsigned lastTag;
    void AssignTagToSym(tagSYM *);
};

// @ 0x1022c160 open 74% frame: the map insert and nine-word copy are present, but /GS omits the cookie and reverses the order of the info and pair slots.
void PointsToAnalysis::AssignTagToSym(tagSYM *sym)
{
    unsigned tag = ++lastTag;
    sym->flags |= 8;
    sym->tag = tag;
    ptrInfo info;
    info.sym = sym;
    std::pair<unsigned, ptrInfo> entry(tag, info);
    tags->insert(std::move(entry));
}
