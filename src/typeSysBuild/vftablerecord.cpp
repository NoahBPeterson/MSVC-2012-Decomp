// Looks up and reads an lfVftable record from the IL type stream map.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct lfVftable;
struct tagILMAP {
    unsigned char *cursor; // 0x00
    unsigned char *base;   // 0x04
};

short __fastcall shread(tagILMAP *map);

namespace TypeSystem {

typedef std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
                           std::equal_to<unsigned int>,
                           UTCPoolAllocator<0x24, std::pair<unsigned int, std::pair<int, long> > > >
    VftableMap;

class ILTRP {
public:
    virtual const lfVftable *GetVftableRecord(unsigned int id);

    char pad_04[0x14];
    VftableMap *vftableMap; // 0x18
    char pad_1c[0x0c];
    tagILMAP *streamA;      // 0x28
    tagILMAP *streamB;      // 0x2c
};
} // namespace TypeSystem

// @ 0x101300d0 forced 0,1,3/2; reg _it$1 ecx; reg t184 eax
const ::lfVftable *TypeSystem::ILTRP::GetVftableRecord(unsigned int id)
{
    VftableMap::iterator it = vftableMap->lower_bound(id);
    tagILMAP *map = it->second.first ? streamA : streamB;
    map->cursor = map->base + it->second.second;
    shread(map);
    return (const ::lfVftable *)map->cursor;
}
