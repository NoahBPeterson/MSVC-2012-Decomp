// build: /O2
// Dominator sets for forward edges. The bit-vector primitives are
// expanded here as in bitvect/storage.cpp, sets.cpp and update.cpp.
#include "context.h"
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
struct tagBV {
    union { BitWord *words; tagBV *nextFree; };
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
    char field_10[8];
    unsigned char flags;
    char field_19[0x9c - 0x19];
    tagBV *dom, *postDom, *dominated;
    char field_a8[0x10];
    unsigned long number;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
char *getmem(unsigned pool, unsigned bytes);
void FgComputeDominatorsGraph(tagFLOWGRAPH *);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);

static __forceinline tagBV *NewSet(unsigned long bits)
{
    tagBV *set = tlsContext.freeVectors[2];
    if (set) {
        tlsContext.freeVectors[2] = set->nextFree;
        set->words = 0;
    } else {
        set = (tagBV *)getmem(2, sizeof(tagBV));
    }
    set->bitCount = bits;
    set->words = (BitWord *)getmem(2, ((bits + 63) >> 6) * sizeof(BitWord));
    set->pool = 2;
    return set;
}

// The last word can be partial. Preserve any bits above the requested range.
static __forceinline void SetAll(tagBV *bv, unsigned long bits)
{
    BitWord *word = bv->words;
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
}

static __forceinline unsigned char Equal(tagBV *a, tagBV *b)
{
    if (a->bitCount != b->bitCount)
        return 0;
    unsigned count = (a->bitCount + 63) >> 6;
    BitWord *right = b->words, *left = a->words;
    for (unsigned i = 0; i < count; ++left, ++right, ++i)
        if (*left != *right)
            return 0;
    return 1;
}

// @ 0x101094f0 forced 0,1,3,4,6,7,9,11,12,13,14,15,8,5,2,10; speed on; reg s19 ebx; reg t427 edx; reg t427#1 ecx; prio s19 first
void FgFindDominatorsGraph(tagFLOWGRAPH *graph)
{
    tagBLOCK *entry = graph->first;
    entry->dom = NewSet(((unsigned long &)tlsContext.blockCount));
    entry->dom->words[0] |= 1;
    for (tagBLOCK *b = entry->next; b; b = b->next) {
        b->dom = NewSet(((unsigned long &)tlsContext.blockCount));
        SetAll(b->dom, ((unsigned long &)tlsContext.blockCount));
    }
    FgComputeDominatorsGraph(graph);
}

// @ 0x10157110 forced 0,2,3,4,5,7,8,9,10,11,12,13,6/1; shrinkwrap off
void FgCorrectDominatorsGraph(tagFLOWGRAPH *graph)
{
    tagBLOCK *entry = graph->first;
    if (entry->dom->bitCount != ((unsigned long &)tlsContext.blockCount)) {
        FgFreeDomInfoGraph(graph);
        FgFindDominatorsGraph(graph);
    } else {
        for (tagBLOCK *b = entry->next; b; b = b->next)
            SetAll(b->dom, ((unsigned long &)tlsContext.blockCount));
        FgComputeDominatorsGraph(graph);
    }
}

// @ 0x101096a0 forced 0,2,3,4,5,6,7,12,13,14,20,21,22,23,24,25,26,29,30,31,32,27,28,8,9,10,11,15,16,17,18,19,1; speed on; frame align pad; reg _arc$1 ebx; prio _arc$1 first; prio _work$1 last; reg _b$1 edi; prio _b$1 first; reg _i$1 ebx; reg _out$1 ebx; reg _old$1 ecx; reg _right$1 eax; reg t579 edx; reg _out$2 ecx; reg t540 ecx; reg _left$1 esi; reg t579#2 eax; reg t544 eax; reg _work$1#2 ecx; prio _right$1 first
void FgComputeDominatorsGraph(tagFLOWGRAPH *graph)
{
    tagBLOCK *entry = graph->first;
    tagBV *work = NewSet(((unsigned long &)tlsContext.blockCount));
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = entry->next; b; b = b->next) {
            if (b->number == ~0UL || !b->incoming)
                continue;
            tagARC *arc = b->incoming;
            if (arc->nextIn && !arc->nextIn->nextIn) {
                BitWord *left = arc->nextIn->source->dom->words;
                BitWord *right = arc->source->dom->words;
                BitWord *out = work->words;
                unsigned n = (work->bitCount + 63) >> 6;
                do {
                    *out = *left & *right;
                    ++right;
                    ++left;
                    ++out;
                } while (--n);
            } else {
                BitWord *out = work->words;
                tagBV *first = arc->source->dom;
                BitWord *in = first->words;
                unsigned n = (first->bitCount + 63) >> 6;
                do {
                    *out++ = *in++;
                } while (--n);
                for (arc = arc->nextIn; arc; arc = arc->nextIn) {
                    out = work->words;
                    tagBV *other = arc->source->dom;
                    in = other->words;
                    n = (other->bitCount + 63) >> 6;
                    do {
                        *out &= *in;
                        ++out;
                        ++in;
                    } while (--n);
                }
            }
            work->words[b->number >> 6] |= BIT_masks[b->number & 63];
            tagBV *old = b->dom;
            if (!Equal(work, old)) {
                b->dom = work;
                work = old;
                changed = 1;
            }
        }
    } while (changed);
    int pool = work->pool;
    work->nextFree = tlsContext.freeVectors[pool];
    tlsContext.freeVectors[pool] = work;
}
