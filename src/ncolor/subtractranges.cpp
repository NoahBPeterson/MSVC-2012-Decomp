// build: ltcg
// Subtract sorted, inclusive ranges from a list of tuple regions. Keep a range
// at the cursor until its end has been passed: it may cover several regions.
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;
    unsigned end;
};

struct tagNCOLRANGE {
    unsigned start;
    unsigned end;
    char pad[0xc];
    int field_14;
};

// @ 0x100c8860 forced 0,1,2,3,4,5,6,7,14,15,16,23,17,18,19,20,21,8,9,10,11,12,13,22; speed off; counts entry=1000 fill @3=1 @4=999 @5=1 @6=999 @13=99 @14=1 @29=999 @30=1 @33=999 @34=1 @37=1 @38=9 @41=1 @42=9 @45=99 @46=1 @53=999 @54=1; reg used$1 edi; reg hi$1#1 edx
int NColSubtractRangesFromTupRegions(tagNCOLRANGE *ranges, int count,
                                    tagNCOLTUPRGN *region, tagNCOLRANGE *out)
{
    int used = 0;
    int i = 0;
    for (; region; region = region->next) {
        unsigned start = region->start;
        unsigned end = region->end;
        unsigned lo, hi;

        // Skip the ranges that end before this region: stop at the first one that
        // overlaps it or lies behind its start.
        for (; i < count; ++i) {
            lo = ranges[i].start;
            hi = ranges[i].end;
            if (lo > end || (lo > start ? lo <= end : start <= hi) || lo >= start)
                break;
        }
        if (i == count) {
            // No range is left, so the region stays whole.
            tagNCOLRANGE *piece = &out[used];
            piece->field_14 = 0;
            piece->start = start;
            piece->end = end;
            ++used;
            continue;
        }

        bool rest = true; // something of the region is left behind the last range
        while (lo <= end) {
            if (lo <= start) {
                if (hi >= end) {
                    rest = false;
                    break;
                }
            } else {
                // The piece in front of the range stays.
                out[used].start = start;
                out[used].end = lo - 1;
                out[used].field_14 = 0;
                ++used;
                if (hi >= end) {
                    rest = false;
                    break;
                }
            }
            start = hi + 1;
            if (++i == count)
                break;
            lo = ranges[i].start;
            hi = ranges[i].end;
        }
        if (rest) {
            tagNCOLRANGE *piece = &out[used];
            piece->field_14 = 0;
            piece->start = start;
            piece->end = end;
            ++used;
        }
    }
    return used;
}
