// Inserting a region into the lifetime's tree of shorter/overlapping/longer ranges. The field at +0x3c
// is the generation tag: a region already stamped with it is not inserted twice.
#include "ncolregion.h"

// @ 0x100c87f0 forced 0,10,11,12,1,2,4,5,3,6,8,9,7
void __fastcall NColInsertIntoTree(tagNCOLREGION **link, tagNCOLREGION *region)
{
    tagNCOLREGION *root = *link;
    if (!root) {
        *link = region;
        return;
    }
    if (root->order == region->order)
        return;
    root->order = region->order;
    if (region->end < (*link)->start)
        NColInsertIntoTree(&(*link)->shorter, region);
    else if (region->start > (*link)->end)
        NColInsertIntoTree(&(*link)->longer, region);
    else {
        NColInsertIntoTree(&(*link)->overlap, region);
        if (region->start < (*link)->start)
            NColInsertIntoTree(&(*link)->shorter, region);
        if (region->end > (*link)->end)
            NColInsertIntoTree(&(*link)->longer, region);
    }
}
