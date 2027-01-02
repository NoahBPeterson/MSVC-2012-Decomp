// Find the range end nearest to a tuple on its lower side.
#include "ncolregion.h"
#include "ncollifetime.h"
#include "ncolranges.h"

// Select the greatest positive range end strictly below limit. The first region wins ties.
// @ 0x100c8b90 forced 0,7,8,9,1,6,2,3,4,5
tagNCOLREGION *NColRegionPrior(tagNCOLLIFETIME *life, unsigned limit, unsigned *bestOut)
{
    tagNCOLREGION *bestRegion = 0;
    unsigned best = 0;
    for (tagNCOLREGION *r = life->regions; r; r = r->next)
        for (tagNCOLTUPRGN *t = r->ranges; t; t = t->next)
            if (limit > t->end && t->end > best) {
                best = t->end;
                bestRegion = r;
            }
    *bestOut = best;
    return bestRegion;
}
