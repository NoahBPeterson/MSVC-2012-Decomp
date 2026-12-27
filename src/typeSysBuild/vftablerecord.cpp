// Looks up and reads an lfVftable record from the IL type stream map.
#include "type_records.h"

struct tagILMAP {
    unsigned char *cursor; // 0x00
    unsigned char *base;   // 0x04
};

short __fastcall shread(tagILMAP *map);

// @ 0x101300d0 forced 0,1,3/2; reg _it$1 ecx; reg t184 eax
const ::lfVftable *TypeSystem::ILTRP::GetVftableRecord(unsigned int id)
{
    VftableMap::iterator it = vftables->lower_bound(id);
    tagILMAP *map = it->second.first ? stream : pchStream;
    map->cursor = map->base + it->second.second;
    shread(map);
    return (const ::lfVftable *)map->cursor;
}
