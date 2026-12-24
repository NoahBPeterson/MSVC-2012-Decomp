// Post-dominator sets, one bit per block. The bit-vector primitives are expanded here as in bitvect/.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
struct tagBV {
    BitWord *words;
    int pool : 8;
    unsigned bitCount : 24;
};
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[0x90];
    tagBV *postDom;                // 0xa0
    char field_a4[4];
    tagBV *field_a8;               // 0xa8
    char field_ac[0xc];
    int number;                    // 0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    void *symbol;
    int field_4;
    tagFLOWGRAPH *graph;           // 0x08
};
struct GraphState {
    char field_0[0xdc50];
    unsigned long count;           // 0xdc50: blocks of the graph
};
extern __declspec(thread) GraphState tls_0;

enum tagMEMPOOL;
tagBV *FbvCreate(tagMEMPOOL pool, unsigned long bits);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void BvFreePbv(tagBV *bv);
void FbvSetBit(tagBV *bv, unsigned long bit);
void FbvAnd(tagBV *dst, tagBV *src);
char *getmem(unsigned pool, unsigned bytes);

static __forceinline tagBV *NewSet(unsigned long bits)
{
    tagBV *set = BvAllocPbv((tagMEMPOOL)2);
    set->bitCount = bits;
    set->words = (BitWord *)getmem(2, ((bits + 63) >> 6) * sizeof(BitWord));
    set->pool = 2;
    return set;
}
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] |= BIT_masks[bit & 63];
}
static __forceinline void ClearBit(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] &= BIT_clear_masks[bit & 63];
}
static __forceinline void Copy(tagBV *dst, tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out++ = *in++;
    } while (--count);
}
static __forceinline unsigned char Equal(tagBV *a, tagBV *b)
{
    if (a->bitCount != b->bitCount)
        return 0;
    BitWord *right = b->words;
    unsigned count = (a->bitCount + 63) >> 6;
    BitWord *left = a->words;
    for (unsigned i = 0; i < count; ++left, ++right, ++i)
        if (*left != *right)
            return 0;
    return 1;
}
static __forceinline void ZeroAll(tagBV *bv)
{
    unsigned count = (bv->bitCount + 63) >> 6;
    BitWord *word = bv->words;
    while (count--)
        *word++ = 0;
}
static __forceinline void Or(tagBV *dst, tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out |= *in;
        ++out;
        ++in;
    } while (--count);
}

// Post-dominators that count forward arcs only.
// @ 0x10085e60 forced 0,20,1,2,3,4,21,5,24,25,18,19,6,7,8,22,23,9,26,29,30,31,32,27,33,13,14,15,10,11,12,34,17,16,28; counts entry=100000 fill bi@9.0=0:0:0 bi@33.0=0:0:0 bi@73.0=0:0:0; speed off; frame align pad; reg s270 ecx; reg t631 edx; slot tv662 -8
void FgFindForwardPostDominators(tagFUNC *f)
{
    tagBLOCK *exit = f->graph->last;
    exit->postDom = FbvCreate((tagMEMPOOL)2, tls_0.count);
    FbvSetBit(exit->postDom, 0);
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        b->postDom = NewSet(tls_0.count);
        SetBit(b->postDom, b->number);
    }
    tagBV *work = FbvCreate((tagMEMPOOL)2, tls_0.count);
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = exit->prev; b; b = b->prev) {
            ZeroAll(work);
            int first = 1;
            for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut) {
                tagBLOCK *to = arc->destination;
                if (b->number < to->number) {
                    if (first) {
                        Or(work, to->postDom);
                        first = 0;
                    } else
                        FbvAnd(work, to->postDom);
                }
            }
            SetBit(work, b->number);
            if (!Equal(work, b->postDom)) {
                Copy(b->postDom, work);
                changed = 1;
            }
        }
    } while (changed);
    for (tagBLOCK *b = f->graph->first; b; b = b->next)
        ClearBit(b->postDom, b->number);
    BvFreePbv(work);
}
