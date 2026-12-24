struct Appearance {
    Appearance *next;
    unsigned position;
};
struct RegionRange {
    RegionRange *next;
    RegionRange *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    char field_0[0x10];
    RegionRange *ranges;
    Appearance *defs;
    Appearance *uses;
};
struct BlockData {
    char field_0[0x24];
    unsigned start;
    char field_28[0xc];
};
// The allocator scratch ranges from minrange.cpp, distinct from the linked region ranges.
struct tagNCOLRANGE {
    unsigned start, end;
    unsigned firstAppear, lastAppear;
    unsigned weight;
    int stopsInside;
};
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) tagNCOLRANGE *tls_f668;

// @ 0x101b0950 forced 0,1,2,3,4,5,6,7,14,8,9,10,11,13,12; reg region edx; reg __tls_array$1#2 esi
unsigned NColLastAppearInBlock(tagNCOLREGION *region, unsigned block)
{
    // Reload the tuple-to-block table for each appearance in both walks.
    unsigned last = 0;
    for (Appearance *u = region->uses; u; u = u->next) {
        unsigned pos = u->position;
        unsigned b = ((unsigned *volatile &)tls_f650)[pos];
        if (b > block)
            break;
        if (b >= block)
            last = pos;
    }
    for (Appearance *d = region->defs; d; d = d->next) {
        unsigned pos = d->position;
        unsigned b = ((unsigned *volatile &)tls_f650)[pos];
        if (b > block)
            break;
        if (b >= block && pos > last)
            last = pos;
    }
    return last;
}

// @ 0x10190d90 forced 0,1,2,3,23,24,4,5,6,16,17,18,19,20,21,22,7,11,12,8,9,10,13,14,15; reg i edx
int NColRangesCover(unsigned first, unsigned last, int count, tagNCOLREGION *region)
{
    tagNCOLRANGE *range = tls_f668;
    int i = 0;
    for (; i < count && range->end < first; ++i, ++range) {
    }
    // As in the original, this reads start even when the scan reaches count.
    if (range->start > first)
        return 0;
    for (; i < count && range->end < last; ++i, ++range) {
        unsigned end = range->end;
        if (tls_f648[tls_f650[end] + 1].start - 1 > end) {
            RegionRange *r = region->ranges;
            while (r) {
                if (r->start > end) {
                    r = 0;
                    break;
                }
                if (r->end == end)
                    break;
                r = r->next;
            }
            if (!r)
                return 0;
        } else if (range->stopsInside)
            return 0;
    }
    if (i == count || range->start > last)
        return 0;
    return 1;
}
