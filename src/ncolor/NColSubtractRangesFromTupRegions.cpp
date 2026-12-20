// Cutting the ranges a tuple region overlaps out of it, leaving the pieces that are left over.

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;                            // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLRANGE {
    unsigned start;                                 // 0x0
    unsigned end;                                   // 0x4
    char pad_8[0xc];
    int field_14;                                   // 0x14, zero for the pieces made here
};

// @ 0x100c8860 open 81% regalloc: the original keeps the region in ebx, spills n and the count, folds the skip test into ja+jae pairs and lays the gap-emit block out of line (profile order); ours keeps the region in edi and merges the two compares
int __fastcall NColSubtractRangesFromTupRegions(tagNCOLRANGE *ranges, int n, tagNCOLTUPRGN *regions, tagNCOLRANGE *out)
{
    int i = 0;
    int count = 0;
    if (!regions)
        return 0;
    do {
        unsigned start = regions->start;
        unsigned end = regions->end;
        unsigned rs = 0, re = 0;
        while (i < n) {
            rs = ranges[i].start;
            re = ranges[i].end;
            if (rs > end)
                break;
            if (start <= re)
                break;
            if (rs > start)
                break;
            if (rs >= start)
                break;
            i++;
        }
        bool covered = false;
        while (i < n && rs <= end) {
            if (rs > start) {
                out[count].field_14 = 0;
                out[count].start = start;
                out[count].end = rs - 1;
                count++;
            }
            if (re >= end) {
                covered = true;
                break;
            }
            start = re + 1;
            i++;
            if (i < n) {
                rs = ranges[i].start;
                re = ranges[i].end;
            }
        }
        if (!covered) {
            out[count].field_14 = 0;
            out[count].start = start;
            out[count].end = end;
            count++;
        }
        regions = regions->next;
    } while (regions);
    return count;
}
