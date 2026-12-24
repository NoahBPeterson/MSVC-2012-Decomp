// Find the range end nearest to a tuple on its lower side.

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    tagNCOLTUPRGN *prev;
    unsigned start;
    unsigned end;                                   // 0xc: last tup of the range, inclusive
};

struct tagNCOLREGION {
    tagNCOLREGION *next;                            // 0x0
    char field_4[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
};

struct tagNCOLLIFETIME {
    char field_0[8];
    tagNCOLREGION *regions;                         // 0x8
};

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
