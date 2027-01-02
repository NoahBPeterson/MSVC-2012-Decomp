#include "ncolranges.h"
struct tagNCOLRANGE {
    char pad_0[8];
    unsigned start, end;
    unsigned count;
    int field_14;
};
char *getmem(unsigned, unsigned);

// @ 0x100c9200 forced 0,1,2,3,4,5,6,16,8,9,10,11,13,14,15,12,7; frame align pad
tagNCOLTUPRGN *NColCheapRangesToMinTupleRegions(tagNCOLRANGE *ranges, int n, int one)
{
    if (one) {
        unsigned count = 0;
        tagNCOLRANGE *best = 0;
        for (int i = 0; i < n; i++, ranges++) {
            unsigned c = ranges->count;
            if (c > count) {
                count = c;
                best = ranges;
            }
        }
        if (!best)
            return 0;
        tagNCOLTUPRGN *r = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
        r->start = best->start;
        r->end = best->end;
        return r;
    }

    tagNCOLTUPRGN *head = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (!ranges[i].count)
            continue;
        tagNCOLTUPRGN *r = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
        r->start = ranges[i].start;
        r->end = ranges[i].end;
        if (head) {
            head->prev = r;
            r->next = head;
        }
        head = r;
    }
    return head;
}
