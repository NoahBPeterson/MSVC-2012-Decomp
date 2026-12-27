// Entering a hot zone: allocate a zone node, link it under its parent (or the TLS list root), and stamp it
// with the block and the count that describe the zone.
#include "fleet/ncolor_internal_s003.h"
#include "context.h"

struct tagHOTZONE {
    tagHOTZONE *parent;                         // 0
    tagHOTZONE *next;                           // 4: first child on the parent's list
    tagHOTZONE *prev;                           // 8: link into that list
    int field_c;
    tagBLOCK *block;                            // 0x10
    int field_14;
    __int64 count;                              // 0x18: sign-extended from the long argument
    int field_20;
};

char *getmem(unsigned pool, unsigned size);

// @ 0x101a4120 forced 0,2,3,1
tagHOTZONE *__fastcall NColEnterHotZone(tagHOTZONE *parent, tagBLOCK *block, long count)
{
    tagHOTZONE *zone = (tagHOTZONE *)getmem(8, 0x28);
    zone->parent = parent;
    zone->next = 0;
    zone->field_14 = 0;
    zone->block = block;
    zone->count = count;
    zone->field_20 = 0;
    if (parent) {
        zone->prev = parent->next;
        parent->next = zone;
    } else {
        zone->prev = tlsContext.zones;
        tlsContext.zones = zone;
    }
    return zone;
}
