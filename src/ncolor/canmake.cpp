// An overlapping register alias must have the same break in availability:
// one range ending at pos and the next starting at nextStart (extraphysavail.cpp).
#include "symbol.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                        // 0
    tagNCOLTUPRGN *prev;
    unsigned start;                             // 8
    unsigned end;                               // 0xc
};

tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x100c7210 forced 0,8,9,1,2,3,4,5,6,7,11,12,10
int __fastcall NColCanMakeAvail(unsigned pos, unsigned nextStart, tagSYM *reg)
{
    for (tagSYM *s = reg->aliases; s; s = s->nextAlias) {
        if (s == reg)
            continue;
        if (s->offset >= reg->size + reg->offset)
            continue;
        if (reg->offset >= s->size + s->offset)
            continue;
        tagNCOLTUPRGN *r = NColFindFirstOverlappingAvailRegion(s, pos, pos);
        if (!r)
            return 0;
        if (r->end != pos)
            return 0;
        if (r->next->start != nextStart)
            return 0;
    }
    return 1;
}
