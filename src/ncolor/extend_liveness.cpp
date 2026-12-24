// build: ltcg
// Extend a value back through its predecessor blocks to a known appearance.
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { MP_8 = 8 };
struct tagSYM {
    char pad_0[0x38];
    unsigned candidate;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char pad_8[8];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses, *appears;
};
struct tagBLOCK;
struct Edge {
    Edge *next, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    Edge *predecessors, *successors;
    char pad_10[0xa8];
    unsigned number;
};
struct BlockData {
    tagBV *liveIn, *liveOut;
    char pad_8[0x1c];
    unsigned first;
    char pad_28[0xc];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *info;
    tagBLOCK **blocks;
    unsigned *blockOf;
};
__declspec(thread) AllocatorTls tls_0;

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFree(tagBV *);
unsigned long SbvNext(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
tagNCOLTUPRGN *NColInsertRange(tagNCOLLIFETIME *, unsigned, unsigned);
void NColMergeAdjacentRanges(tagNCOLTUPRGN *);

// The two walks are local to the link, as in walks.cpp.
__declspec(noinline) int NColBlIsSucc(tagBLOCK *succ, tagBLOCK *block)
{
    for (Edge *edge = block->successors; edge; edge = edge->next)
        if (edge->to == succ)
            return 1;
    return 0;
}

__declspec(noinline) tagNCOLTUPRGN *NColFindNearestRange(tagNCOLTUPRGN *range, unsigned pos)
{
    for (tagNCOLTUPRGN *p = range->next; p; p = p->next) {
        if (p->start > pos)
            return range;
        range = p;
    }
    return range;
}

static __forceinline tagBV *newSet()
{
    tagBV *set = BvAllocPbv(MP_8);
    set->pool = MP_8;
    return set;
}

// The original computes the entry's address by itself in these places.
static __forceinline BlockData *InfoOf(unsigned block)
{
    BlockData *info = &tls_0.info[block];
    __assume(info != 0);
    return info;
}

// @ 0x10186880 forced counts entry=10000 fill bi@57.0=0:0:0 bi@133.0=0:0:0 bi@9.0=0:0:0 L7#1=40/60 L10#1=40/60 L20#1=20/80 L25#1=20/80 L28#1=95/5 L34#1=60/40 L37#1=40/60 L49#1=20/80 L52#1=1/99 L52#2=1/99 L52#3=1/99; speed off; frame align pad; prio _set$1 first; reg t514 edx; reg t515 ecx; reg t516 ecx; reg t523 eax; corder _block$1 < _bit$1; order 0 15 < 19
void NColExtendLiveness(tagNCOLLIFETIME *life, unsigned pos)
{
    unsigned bit = life->sym->candidate;
    tagBV *pending = newSet();
    unsigned block = tls_0.blockOf[pos];
    BlockData *info = &tls_0.info[block];
    SbvSetBit(info->liveIn, bit);
    for (Edge *edge = tls_0.blocks[block]->predecessors; edge; edge = edge->nextPred) {
        unsigned pred = edge->from->number;
        tagBV *out = InfoOf(pred)->liveOut;
        if (!SbvTestBit(out, bit)) {
            SbvSetBit(out, bit);
            SbvSetBit(pending, pred);
        }
    }
    NColInsertRange(life, info->first, pos);

    // A predecessor with an appearance only needs its last range extended.
    tagBV *known = newSet();
    SbvSetBit(known, block);
    for (tagNCOLTUPNUMLIST *p = life->appears; p; p = p->next)
        SbvSetBit(known, tls_0.blockOf[p->position]);

    // Other predecessors become live throughout the block.
    tagBV *through = newSet();
    while (pending->head) {
        unsigned b = SbvNext(pending);
        SbvClrBit(pending, b);
        if (SbvTestBit(known, b)) {
            unsigned last = InfoOf(b + 1)->first - 1;
            NColFindNearestRange(life->ranges, last)->end = last;
        } else {
            SbvSetBit(through, b);
            SbvSetBit(tls_0.info[b].liveIn, bit);
            for (Edge *edge = tls_0.blocks[b]->predecessors; edge; edge = edge->nextPred) {
                unsigned pred = edge->from->number;
                tagBV *out = InfoOf(pred)->liveOut;
                if (!SbvTestBit(out, bit)) {
                    SbvSetBit(out, bit);
                    SbvSetBit(pending, pred);
                }
            }
        }
    }
    SbvFree(pending);
    SbvFree(known);

    // Walk the through blocks in order and join adjacent ranges across real edges.
    tagNCOLTUPRGN *range = 0;
    for (unsigned number = SbvNext(through); number != ~0u; number = SbvNext(0)) {
        BlockData *data = &tls_0.info[number];
        tagBLOCK *current = tls_0.blocks[number];
        if (range && range->end + 1 == data->first && NColBlIsSucc(current, current->prev))
            range->end = data[1].first - 1;
        else
            range = NColInsertRange(life, data->first, data[1].first - 1);
    }
    NColMergeAdjacentRanges(life->ranges);
    SbvFree(through);
}
