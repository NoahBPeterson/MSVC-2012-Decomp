// Updating the first-appearance position of a region.
#include "fleet/ncolor_s003.h"

// @ 0x101b44d0 forced 0,1,2,8,3/4,5,7,6
void NColUpdateRegionFirstAppear(tagNCOLREGION *region, unsigned position)
{
    if (region->field_1c[2] != position)
        return;
    NCOLUSE *first = (NCOLUSE *)region->field_14;
    NCOLUSE *uses = region->uses;

    if (!first) {
        if (uses)
            region->field_1c[2] = uses->position;
    } else {
        unsigned pos = first->position;
        if (uses && uses->position < pos)
            region->field_1c[2] = uses->position;
        else
            region->field_1c[2] = pos;
    }
}
