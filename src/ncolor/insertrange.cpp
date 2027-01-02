// Inserting a tup range into a lifetime's sorted range list.
#include "ncolranges.h"
#include "pool.h"

struct tagNCOLLIFETIME {
    char field_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
};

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
