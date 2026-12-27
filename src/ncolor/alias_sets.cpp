// Build one sparse overlap set per physical register. Index zero is reserved.
#include "context.h"
enum { NUM_REGS = 0x16c };
struct tagSYM {
    char pad_0[0xc];
    tagSYM *widest, *next;
    char pad_14[0xc];
    unsigned number;
    int size, offset;
    char pad_2c[0x38];
};

// The list already restricts both symbols to the same register family.
static __forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};
enum tagMEMPOOL : int;
char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);

static __forceinline tagSBV *getOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void setBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = getOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};

// @ 0x10188390 forced 0,1,2,3,4,5,6,9,10,7,8,11,13,14,15,16,17,12; frame align pad
tagBV **InitNColPhsyregOverlapsBvs::create_new_value()
{
    tagBV **sets = (tagBV **)getmem(5, NUM_REGS * sizeof(tagBV *));
    for (unsigned i = 1; i < NUM_REGS; ++i) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)5);
        bv->pool = 5;
        // The original addresses the register table through the TLS state at offset eight.
        CContext *state = &tlsContext;
        __assume(state != 0);
        tagSYM *reg = &state->registers[i];
        for (tagSYM *other = reg->widest; other; other = other->next) {
            if (overlaps(reg, other))
                setBit(bv, other->number);
        }
        sets[i] = bv;
    }
    return sets;
}
