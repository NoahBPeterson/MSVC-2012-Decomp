// Inserting a tup range into a lifetime's sorted range list.
#include "ncollifetime.h"
#include "ncolranges.h"
#include "pool.h"

tagNCOLTUPRGN *NColFindNearestRange(tagNCOLTUPRGN *, unsigned);

// @ 0x10187440 exact
tagNCOLTUPRGN *NColInsertRange(tagNCOLLIFETIME *life, unsigned start, unsigned end)
{
    tagNCOLTUPRGN *near = NColFindNearestRange(life->ranges, start);
    tagNCOLTUPRGN *next = near->next;
    tagNCOLTUPRGN *item = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
    item->start = start;
    item->end = end;
    item->next = next;
    item->prev = near;
    near->next = item;
    if (next)
        next->prev = item;
    return item;
}
