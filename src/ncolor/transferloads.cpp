// build: ltcg
// Adding loads where a value moves between traces: for each nested block whose cluster lies outside the
// given window, the point recorded for that cluster is split out of its region and loaded.
struct BlockForTransfer;
struct BlockNest {
    BlockNest *next;                        // 0
    char pad[8];                            // 4
    BlockForTransfer *nested;               // 0xc
};
struct BlockForTransfer {
    char pad[0xc];
    BlockNest *nests;                       // 0xc
    char pad2[0xb8 - 0x10];
    unsigned cluster;                       // 0xb8
};

struct tagSYM;
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLRANGE {
    unsigned begin, end, firstAppear, lastAppear, weight;
    int stopsInside;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLIFETIME {
    char pad_0[4];
    tagSYM *sym;
    char pad_8[0x14];
    tagNCOLTUPNUMLIST *positions;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses;
    char pad_1c[8];
    unsigned start, end;
    char pad_2c[0x14];
};
struct BlockData {
    char pad[0x24];
    unsigned field_24;                      // 0x24
    char pad2[0x34 - 0x28];                 // the array is strided 0x34
};

struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *data;
    BlockForTransfer **blocks;
    unsigned *blockOf;
    char pad_f654[0x14];
    tagNCOLRANGE *input, *residual;
};
__declspec(thread) AllocatorTls tls_0;

char *getmem(unsigned, unsigned);
tagNCOLTUPRGN *NColRangesToMinTupleRegions(tagNCOLLIFETIME *, tagNCOLRANGE *, int, int);
int NColSubtractRangesFromTupRegions(tagNCOLRANGE *, int, tagNCOLTUPRGN *, tagNCOLRANGE *);
unsigned NColFillInRangesAppears(tagNCOLTUPNUMLIST *, tagNCOLRANGE *, int);
tagNCOLTUPNUMLIST *NColReverseTupNumList(tagNCOLTUPNUMLIST *);

// As in removeuse.cpp. The link sees that the region and position survive the search.
__declspec(noinline) tagNCOLTUPRGN *NColTupInRegion(tagNCOLREGION *region, unsigned pos)
{
    for (tagNCOLTUPRGN *r = region->ranges; r; r = r->next) {
        if (pos < r->start)
            return 0;
        if (pos <= r->end)
            return r;
    }
    return 0;
}

unsigned NColLoadPoint(unsigned, unsigned, tagSYM *);
void NColInsertTupRegion(tagNCOLREGION *, unsigned, unsigned);
void NColExtraLoad(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, unsigned, tagNCOLLIFETIME *);

// @ 0x100c70b0 forced 0,11,1,2,10,12/3,4,5,6,7,8,9; shrinkwrap off; reg t232 ecx
void __fastcall NColAddTransferLoads(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                                      unsigned reg, tagNCOLLIFETIME *srcLife,
                                      unsigned first, unsigned last)
{
    unsigned number = tls_0.blockOf[reg];
    BlockForTransfer *block = tls_0.blocks[number];
    for (BlockNest *nest = block->nests; nest; nest = nest->next) {
        unsigned cluster = nest->nested->cluster;
        if (cluster > last || cluster < first) {
            unsigned point = tls_0.data[cluster].field_24;
            tagNCOLTUPRGN *tup = NColTupInRegion(region, point);
            if (tup) {
                unsigned oldEnd = tup->end;
                unsigned loaded = NColLoadPoint(point + 1, oldEnd, life->sym);
                if (point > tup->start) {
                    tup->end = point - 1;
                    NColInsertTupRegion(region, loaded, oldEnd);
                } else {
                    tup->start = loaded;
                }
                NColExtraLoad(life, region, loaded, cluster, srcLife);
            }
        }
    }
}

// Split the processed portion from the ranges that still need a register.
// @ 0x100c7a20 forced 0,1,2,3,4,5,7,8,9,10,11,12,13,14,15,16,18,19,20,21,23,17,6,22
tagNCOLREGION *NColSeparateProcessedRegion(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                                          tagNCOLREGION *pending, int count)
{
    tagNCOLRANGE *input = tls_0.input;
    tagNCOLTUPRGN *processed = NColRangesToMinTupleRegions(life, input, count, 1);
    int n = 0;
    tagNCOLTUPRGN *p = processed;
    do {
        input[n].begin = p->start;
        input[n].end = p->end;
        p = p->next;
        ++n;
    } while (p);
    tagNCOLRANGE *rest = tls_0.residual;
    n = NColSubtractRangesFromTupRegions(input, n, region->ranges, rest);
    region->ranges = processed;
    if (!n || !NColFillInRangesAppears(life->positions, rest, n))
        return pending;

    tagNCOLTUPRGN *remaining = NColRangesToMinTupleRegions(life, rest, n, 0);
    tagNCOLREGION *other = (tagNCOLREGION *)getmem(8, sizeof(tagNCOLREGION));
    other->ranges = remaining;
    tagNCOLTUPNUMLIST *defs = region->defs;
    tagNCOLTUPNUMLIST *uses = region->uses;
    region->start = 0;
    region->end = 0;
    region->defs = 0;
    region->uses = 0;
    region->next = other;
    defs = NColReverseTupNumList(defs);
    uses = NColReverseTupNumList(uses);
    while (defs) {
        tagNCOLTUPNUMLIST *next = defs->next;
        unsigned pos = defs->position;
        tagNCOLREGION *r = NColTupInRegion(region, pos) ? region : region->next;
        defs->next = r->defs;
        r->defs = defs;
        r->start = pos;
        if (!r->end)
            r->end = pos;
        defs = next;
    }
    while (uses) {
        tagNCOLTUPNUMLIST *next = uses->next;
        unsigned pos = uses->position;
        tagNCOLREGION *r = NColTupInRegion(region, pos) ? region : region->next;
        uses->next = r->uses;
        r->uses = uses;
        if (r->start > pos || !r->start)
            r->start = pos;
        if (r->end < pos)
            r->end = pos;
        uses = next;
    }
    other = region->next;
    region->next = 0;
    while (other) {
        tagNCOLREGION *next = other->next;
        other->next = pending;
        pending = other;
        other = next;
    }
    return pending;
}
