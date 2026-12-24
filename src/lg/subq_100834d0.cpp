// BLOCK.reach: for each block the set of the blocks that reach it (fixed point over the predecessors), lg.obj.
// build: /O2
#include "pool.h"
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagBV {
    union {
        BitWord *words;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;               // 0x00
    tagARC *nextPred;              // 0x04
    tagBLOCK *source;              // 0x08
    tagBLOCK *destination;         // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    tagARC *incoming;              // 0x08
    tagARC *outgoing;              // 0x0c
    char field_10[0x98];
    tagBV *reach;                  // 0xa8
    char field_ac[0xc];
    int number;                    // 0xb8, -1: not numbered
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

enum tagMEMPOOL { POOL_7 = 7 };

struct ThreadState {
    char field_0[0xdc48];
    unsigned long blockCount;      // 0xdc50 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) unsigned long tls_dc50;   // the same, read without the pointer to the state
extern __declspec(thread) tagBV *tls_5e4;           // the free bit vectors of pool 7

tagBV *BvAllocPbv(tagMEMPOOL pool);
tagBV *FbvInit(tagBV *bv, tagMEMPOOL pool, unsigned long bits);

// The bit-vector functions of bitvect.obj, inlined here in the original (src/bitvect has them on their own).
static __forceinline tagBV *Take()
{
    tagBV *bv = tls_5e4;
    if (!bv)
        return (tagBV *)getmem(7, sizeof(tagBV));
    tls_5e4 = bv->nextFree;
    bv->words = 0;
    return bv;
}

static __forceinline tagBV *FbvCreate(tagMEMPOOL pool, unsigned long bits)
{
    tagBV *bv = Take();
    bv->bitCount = bits;
    bv->words = (BitWord *)getmem(pool, ((bits + 63) >> 6) * sizeof(BitWord));
    bv->pool = pool;
    return bv;
}

static __forceinline void FbvSetBit(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] |= BIT_masks[bit & 63];
}

static __forceinline void FbvOr(tagBV *dst, tagBV *src)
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

static __forceinline void FbvCopy(tagBV *dst, tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out++ = *in++;
    } while (--count);
}

static __forceinline unsigned char FbvCmp(tagBV *a, tagBV *b)
{
    if (a->bitCount != b->bitCount)
        return 0;
    unsigned count = (a->bitCount + 63) >> 6;
    BitWord *right = b->words;
    BitWord *left = a->words;
    for (unsigned i = 0; i < count; ++left, ++right, ++i)
        if (*left != *right)
            return 0;
    return 1;
}

static __forceinline unsigned long BlockCount()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->blockCount;
}

// @ 0x100834d0 forced 0,1,2,3,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,31,32,33,34,27,28,29,30/4; conv ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z align; reg _block$1 edi; reg _bv$1 edi; reg _arc$1 ebx; reg s273 ecx; reg t595 edx; prio _block$1 first; reg t570 edx; reg t569 ecx; reg _out$1#3 edx; reg _in$1#3 esi; reg _count$1#2 ecx; reg _count$1#4 ebx; reg _right$1 ecx; reg t591 esi; prio _i$1 last; frame align pad
void LgFindReachableGraph(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        if (block->number != -1) {
            block->reach = FbvCreate(POOL_7, tls_dc50);
            FbvSetBit(block->reach, block->number);
        }
    }
    tagBV *work = FbvInit(BvAllocPbv(POOL_7), POOL_7, BlockCount());
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *block = graph->first; block; block = block->next) {
            if (block->number == -1)
                continue;
            FbvCopy(work, block->reach);
            for (tagARC *arc = block->incoming; arc; arc = arc->nextPred)
                if (arc->source->number != -1)
                    FbvOr(work, arc->source->reach);
            if (!FbvCmp(work, block->reach)) {
                FbvCopy(block->reach, work);
                changed = 1;
            }
        }
    } while (changed);
}
