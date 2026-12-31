#include "block.h"
struct tagHOTZONE;
struct tagHOTZONE {
    tagHOTZONE *parent;
    char field_4[8];
    tagBLOCK *last;
    tagBLOCK *first;
    int field_14;
    __int64 weight;
};
tagHOTZONE *NColEnterHotZone(tagHOTZONE *, tagBLOCK *, long);

// The post-test keeps the parent load at the loop head rather than duplicating it on the cold path.
// @ 0x101a0500 forced 0,1,11,2,3,4/5,6,7,8,9,10; frame align on
tagHOTZONE *NColLeaveHotZone(tagHOTZONE *zone, tagBLOCK *last, unsigned weight)
{
    tagHOTZONE *parent;
    do {
        parent = zone->parent;
        if (!parent)
            break;
        if (weight <= parent->weight)
            break;
        zone = NColEnterHotZone(zone, zone->first, (long)zone->weight);
        for (tagBLOCK *b = last; b; b = b->next) {
            if (b->zone == zone->parent)
                b->zone = zone;
            if (b == zone->first)
                break;
        }
        zone->parent->weight = weight;
    } while (zone);
    zone->last = last;
    return parent;
}
