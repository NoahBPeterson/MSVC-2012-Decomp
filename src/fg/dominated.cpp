// build: /O2
// Transpose the dominator sets by walking every bit of each input.
// The first call starts the iterator. Later steps are inlined.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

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
    int number;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
extern const BitWord BIT_clear_masks[];
enum tagMEMPOOL { GraphPool = 2 };
struct GraphState8 {
    char field_8[0xdc50 - 8];
    unsigned long count;
};
extern __declspec(thread) GraphState8 tls_8;
#pragma pack(push, 4)
struct tagFBVNEXTPOS {
    BitWord *word;
    BitWord remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)
char *getmem(unsigned pool, unsigned bytes);
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagBLOCK *FgFindBlock(int);

static __forceinline tagBLOCK *FindBlockFrom(tagBLOCK *block, int id)
{
    do {
        if (block->number == id)
            return block;
        if (block->number > id)
            break;
        block = block->next;
    } while (block);
    return FgFindBlock(id);
}

static __forceinline int NextDominator(tagFBVNEXTPOS *start, BitWord *&next, BitWord &remaining, unsigned &index)
{
    if (!remaining) {
        unsigned count = start->vector->bitCount;
        do {
            if (++index * 64 >= count)
                return -1;
            remaining = *++next;
        } while (!remaining);
    }
    unsigned long word;
    unsigned base;
    if ((unsigned long)remaining) {
        base = 0;
        word = (unsigned long)remaining;
    } else {
        base = 32;
        word = (unsigned long)(remaining >> 32);
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return -1;
    bit += base;
    unsigned id = index * 64 + bit;
    if (id >= start->vector->bitCount)
        return -1;
    remaining &= BIT_clear_masks[id & 63];
    return id;
}

// @ 0x100839d0 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,15,19,20,22,23,24,25,26,21,16,17,18/11,14; reg _walk$3 edi; reg _walk$4 ebx; prio _walk$1 last; prio _walk$2 last; prio _pos$1 last; order 5 4 < 3
void FgFindDominatedGraph(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *b = graph->first; b; b = b->next) {
        GraphState8 *state = &tls_8;
        __assume(state != 0);
        unsigned bits = state->count;
        tagBV *set = BvAllocPbv(GraphPool);
        set->bitCount = bits;
        set->words = (BitWord *)getmem(GraphPool, ((bits + 63) >> 6) * sizeof(BitWord));
        set->pool = GraphPool;
        b->dominated = set;
    }
    for (tagBLOCK *b = graph->first; b; b = b->next) {
        tagBLOCK *owner = b;
        tagFBVNEXTPOS pos;
        int id = FbvNextEx(b->dom, &pos);
        if (id != -1) {
            // The walk goes on in a copy of the iterator that no callee can see.
            tagFBVNEXTPOS walk;
            walk.index = pos.index;
            walk.remaining = pos.remaining;
            walk.word = pos.word;
            do {
                if (id >= owner->number) {
                    owner = FindBlockFrom(owner, id);
                } else {
                    for (owner = graph->first; owner && owner->number != id; owner = owner->next)
                        ;
                }
                unsigned bit = b->number;
                owner->dominated->words[bit >> 6] |= BIT_masks[bit & 63];
                id = NextDominator(&pos, walk.word, walk.remaining, walk.index);
            } while (id != -1);
        }
    }
}
