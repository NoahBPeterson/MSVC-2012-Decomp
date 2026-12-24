// build: ltcg
// Widen an allocation window inside a gap, stopping at splits and loop boundaries.
struct tagBLOCK;
struct ZoneExit;
struct tagBV {
    unsigned __int64 *words;
};
struct tagHOTZONE {
    tagHOTZONE *parent;
    char pad_4[8];
    tagBLOCK *first, *last;                     // 0xc, 0x10
    ZoneExit *exits;                            // 0x14
    char pad_18[8];
    int field_20;                               // 0x20
};
struct ZoneLink {
    char pad_0[0xc];
    tagHOTZONE *zone;
};
struct ZoneExit {
    ZoneLink *link;
    ZoneExit *next;
};
struct Arc {
    Arc *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[4];
    Arc *preds, *succs;
    char pad_10[0x9c - 0x10];
    tagBV *dominators, *postDominators;         // 0x9c, 0xa0
    char pad_a4[0x10];
    tagHOTZONE *zone;
    unsigned cluster;
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *data;
    tagBLOCK **blocks;
    unsigned *blockOf;
};
__declspec(thread) AllocatorTls tls_0;
int NColZoneIsProblematic(tagHOTZONE *);
int NColHotZoneIsParent(tagHOTZONE *, tagHOTZONE *);
unsigned char FgHasBackArc(tagBLOCK *);
int NColBlDominatesBl(unsigned, unsigned);
int NColBlPostDominatesBl(unsigned, unsigned);

// @ 0x100c6a40 forced 0,1,18,19,20,2,3~,21,22,23,24,5,6,4,7,8,9,10,11,12,13,14,15,25,17,32,33,34,35,36,37,38,16,26,27,28,29,45,44,49,46,47,48,30,39,40,41,42,43,50,51,52,60,54,55,53,56,57,58,59,31,61; speed off; counts entry=1000 fill
void NColAdjustWindow(unsigned *first, unsigned *last, unsigned gapStart, unsigned gapEnd)
{
    unsigned end = *last;
    unsigned begin = *first;
    unsigned *blockOf = tls_0.blockOf;
    // The gap's blocks. The register allocator repeats these two loads at most of their uses.
    unsigned limit = blockOf[gapEnd];
    unsigned lower = blockOf[gapStart];
    tagBLOCK **blocks = tls_0.blocks;

    for (tagHOTZONE *zone = blocks[blockOf[begin]]->zone; zone; zone = zone->parent) {
        if (NColZoneIsProblematic(zone))
            break;
        unsigned a = zone->first->cluster;
        unsigned b = zone->last->cluster;
        if (lower >= a || limit <= b)
            break;
        begin = tls_0.data[a].start - 1;
        end = tls_0.data[b + 1].start;
    }

    unsigned hi = blockOf[end];
    while (hi < limit) {
        tagBLOCK *block = blocks[hi];
        Arc *arc = block->succs;
        while (arc && !arc->to->preds->nextIn)
            arc = arc->nextOut;
        if (arc || FgHasBackArc(block))
            break;
        tagHOTZONE *zone = block->zone;
        if (zone && !NColBlPostDominatesBl(zone->last->cluster, hi))
            break;
        unsigned j = hi + 1;
        if (j > limit)
            break;
        tagBLOCK **next = &blocks[j];
        do {
            if ((*next)->zone == zone) {
                if (NColBlPostDominatesBl(j, hi)) {
                    if (NColBlDominatesBl(hi, j))
                        break;
                } else if (FgHasBackArc(*next)) {
                    j = limit + 1;
                    break;
                }
            }
            j++;
            next++;
        } while (j <= blockOf[gapEnd]);         // read again: `limit` would make one test of this and the next
        if (j > limit)
            break;
        hi = j;
    }

    unsigned lo = blockOf[begin];
    while (lo > lower) {
        Arc *arc = blocks[lo]->preds;
        while (arc && !arc->from->succs->nextOut)
            arc = arc->nextIn;
        if (arc)
            break;
        // The unsigned search assumes a positive lower block or a reachable dominator.
        unsigned j = lo - 1;
        if (j < lower)
            break;
        do {
            if (NColBlDominatesBl(j, lo) && NColBlPostDominatesBl(lo, j))
                break;
        } while (--j >= lower);
        if (j < lower)
            break;
        lo = j;
    }

    unsigned finalFirst = lo == lower ? gapStart : tls_0.data[lo].start;
    unsigned finalLast = hi == limit ? gapEnd : tls_0.data[hi + 1].start - 1;
    *first = finalFirst;
    *last = finalLast;
}

// The callees' bodies, as in problematic.cpp, queries.cpp, fg/queries.cpp and bitvect/operations.cpp. With them the link sees
// that no call writes memory (the limits above can be folded) and that the two zone tests leave ecx alone.
__declspec(noinline) int NColZoneIsProblematic(tagHOTZONE *zone)
{
    if (zone->field_20)
        return 1;
    ZoneExit *exit = zone->exits;
    if (!exit)
        return 1;
    tagBLOCK *after = zone->last->next;
    while (exit) {
        for (tagHOTZONE *z = exit->link->zone; z; z = z->parent) {
            if (z->first != after && !NColHotZoneIsParent(zone, z->first->zone))
                return 1;
        }
        exit = exit->next;
    }
    return 0;
}

__declspec(noinline) int NColHotZoneIsParent(tagHOTZONE *zone, tagHOTZONE *inner)
{
    for (; inner; inner = inner->parent)
        if (zone == inner)
            return 1;
    return 0;
}

extern const unsigned __int64 BIT_masks[];
__declspec(noinline) unsigned char FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}

__declspec(noinline) int NColBlDominatesBl(unsigned a, unsigned b)
{
    return FbvTestBit(tls_0.blocks[b]->dominators, a);
}

__declspec(noinline) int NColBlPostDominatesBl(unsigned a, unsigned b)
{
    return FbvTestBit(tls_0.blocks[b]->postDominators, a);
}

__declspec(noinline) unsigned char FgHasBackArc(tagBLOCK *block)
{
    for (Arc *arc = block->succs; arc; arc = arc->nextOut)
        if (arc->to->cluster <= block->cluster)
            return 1;
    return 0;
}
