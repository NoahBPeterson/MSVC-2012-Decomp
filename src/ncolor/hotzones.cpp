// Prune the nested hot zones before testing their parent.
#include "context.h"
struct tagHOTZONE;
struct tagBLOCK {
    tagBLOCK *prev;
    char pad_4[0xb0];
    tagHOTZONE *zone;
};
struct tagHOTZONE {
    tagHOTZONE *parent;
    tagHOTZONE *child;
    tagHOTZONE *next;
    tagBLOCK *first, *last;
    int field_14;
    __int64 count;
};
int NColZoneIsProblematic(tagHOTZONE *);

// @ 0x102224a0 exact
void NColPruneProblematicHotZones(tagHOTZONE *zone)
{
    tagHOTZONE *previous = 0;
    for (; zone; previous = zone, zone = zone->next) {
        NColPruneProblematicHotZones(zone->child);
        if (zone->count && NColZoneIsProblematic(zone)) {
            tagHOTZONE *parent = zone->parent;
            tagHOTZONE *child = zone->child;
            while (child) {
                child->parent = parent;
                if (!child->next)
                    break;
                child = child->next;
            }
            // When there are children, bridge the last one to the next sibling.
            if (child)
                child->next = zone->next;
            if (previous)
                previous->next = zone->child;
            else if (parent)
                parent->child = zone->child;
            else
                tlsContext.zones = zone->child;
            for (tagBLOCK *b = zone->first; b; b = b->prev) {
                if (b->zone == zone)
                    b->zone = parent;
                if (b == zone->last)
                    break;
            }
        }
    }
}
