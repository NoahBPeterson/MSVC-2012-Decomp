// Numbering the regions of a sorted tree in order, then inserting them into another tree.
#include "ncolregion.h"

void NColInsertIntoTree(tagNCOLREGION **, tagNCOLREGION *);

// @ 0x100c87a0 forced 0,1,3,2; counts entry=1000 bi@1.0=0:0:0 fill; speed off; shrinkwrap off
void NColWalkSortedTree(tagNCOLREGION **root, tagNCOLREGION *region, unsigned *counter)
{
    while (region) {
        tagNCOLREGION *left = region->shorter;
        tagNCOLREGION *right = region->longer;
        region->shorter = 0;
        region->longer = 0;
        NColWalkSortedTree(root, left, counter);
        region->order = ++*counter;
        NColInsertIntoTree(root, region);
        region = right;
    }
}
