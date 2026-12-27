// Weight appearances in sorted ranges, keeping the list cursor between ranges.
#include "context.h"
struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear;
    unsigned weight;
    int stopsInside;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};

// @ 0x100c8980 forced 0,1,2,3,4,12,13,14,5,6,7,8,10,11,9
unsigned __fastcall NColFillInRangesAppears(tagNCOLTUPNUMLIST *list, tagNCOLRANGE *ranges, int n)
{
    int weighted = tlsContext.favorSpeed;
    unsigned total = 0, weight = 0;
    if (n > 0) {
        do {
            ranges->firstAppear = 0;
            ranges->lastAppear = 0;
            ranges->weight = 0;
            for (; list; list = list->next) {
                unsigned pos = list->position;
                if (pos < ranges->begin)
                    continue;
                if (pos > ranges->end)
                    break;
                if (!ranges->firstAppear) {
                    weight = 0;
                    ranges->firstAppear = pos;
                }
                if (weighted) {
                    unsigned add = 1u << tlsContext.zoneDepth[pos];
                    total += add;
                    weight += add;
                } else {
                    ++total;
                    ++weight;
                }
                ranges->weight = weight;
                ranges->lastAppear = pos;
            }
            ++ranges;
        } while (--n);
    }
    return total;
}
