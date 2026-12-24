// build: /O2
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
void FbvSetAll(tagBV *bv, unsigned long bits);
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
    BitWord *to = dst->words;
    unsigned words = (src->bitCount + 63) >> 6;
    BitWord *from = src->words;
    do {
        *to++ = *from++;
    } while (--words);
}
static __forceinline void And(tagBV *dst, tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out &= *in;
        ++out;
        ++in;
    } while (--count);
}
static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    return (bv->words[bit >> 6] & BIT_masks[bit & 63]) != 0;
}

// @ 0x1006ebd0 open 93% regalloc: with a guessed profile, the registers and two reads of postDom kept apart (all c2force) only one copy is left, `mov eax, ecx` for `at` before the word pointer is read; the block order is then the rest
static __forceinline tagBV *PostDom(tagBLOCK *b)
{
    __assume(b != 0);
    return b->postDom;
}

void FgFindPostDominators(tagFUNC *f)
{
    tagBLOCK *exit = f->graph->last;
    exit->postDom = FbvCreate((tagMEMPOOL)2, tls_0.count);
    FbvSetBit(exit->postDom, 0);
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        b->postDom = NewSet(tls_0.count);
        if (b != exit
            && TestBit(exit->field_a8, b->number))
            FbvSetAll(b->postDom, tls_0.count);
        else
            FbvSetBit(b->postDom, b->number);
    }
    tagBV *work = FbvCreate((tagMEMPOOL)2, tls_0.count);
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *at = exit->prev; at; at = at->prev) {
            // Every bit; the last word can be partial.
            unsigned long bits = tls_0.count;
            BitWord *word = work->words;
            unsigned long last = ((bits + 63) >> 6) - 1;
            unsigned long i;
            for (i = 0; i < last; ++i)
                *word++ = ~BitWord(0);
            unsigned long start = i << 6;
            unsigned long remaining = bits - start;
            if (remaining == 64)
                *word = ~BitWord(0);
            else if (remaining)
                for (unsigned long j = 0; j < remaining; ++j)
                    *word |= BIT_masks[(start + j) & 63];
            for (tagARC *arc = at->outgoing; arc; arc = arc->nextOut)
                And(work, arc->destination->postDom);
            SetBit(work, at->number);
            // Has the set changed?
            bool same = true;
            if (work->bitCount != PostDom(at)->bitCount)
                same = false;
            else {
                BitWord *right = PostDom(at)->words;
                unsigned n = (work->bitCount + 63) >> 6;
                BitWord *left = work->words;
                for (unsigned k = 0; k < n; ++left, ++right, ++k)
                    if (*left != *right) {
                        same = false;
                        break;
                    }
            }
            if (!same) {
                Copy(PostDom(at), work);
                changed = 1;
            }
        }
    } while (changed);
    for (tagBLOCK *each = f->graph->first; each; each = each->next)
        ClearBit(each->postDom, each->number);
    BvFreePbv(work);
}
