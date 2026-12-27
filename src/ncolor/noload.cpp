// build: ltcg
// Whether a lifetime's definition at a position needs no load.
#include "fleet/ncolor_internal_s003.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(sym)
CHECKED_READ(field_14)

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                                   // 0xc
    char pad2[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28: in the home symbol
    char pad3[0xc];
    unsigned candidate;                             // 0x38
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad[0xc];
    tagNCOLTUPNUMLIST *field_14;                    // 0x14
    char pad2[0x14];
    tagBV *field_2c;                                // 0x2c
};

struct BlockData {
    tagBV *live;                                    // 0x0
    char pad[0x30];
};

extern const unsigned __int64 BIT_masks[];
#pragma pack(push, 4)
struct SparseWord {
    unsigned long firstBit;
    unsigned __int64 bits;
    SparseWord *next;
};
#pragma pack(pop)
// A stand-in for the body in src/bitvect/sets.cpp: the compiler has to know that the test changes nothing.
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *node = *(SparseWord **)bv;
    while (node && node->firstBit < (bit & ~63))
        node = node->next;
    if (!node || node->firstBit != (bit & ~63))
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline int BytesOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

// Kinds 1 and 2: a register or memory operand. The original keeps the masked value in the first search only, so the second
// search has the test itself.
static __forceinline int IsRegOrMem(Tuple *t)
{
    int mask = 1 << t->kind;
    mask &= 6;
    return mask;
}

// @ 0x1006b660 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,21,22,23,24,33,34,25,26,27,28,29,18,35,36,30,31,32; speed off; counts entry=10000000 fill L3#1=9877297/122703 @11=19755 @12=9857542 L8#1=57553/9822789 L10#1=346288/9476501 L10#2=9442532/33969 L14#1=9476493/381049 @43=41449 @44=9435044 L20#1=18249/9106424 L20#2=9088212/18212 L24#1=9416174/18870 L26#1=32172/9425451 @9=381177 @10=22800 L31#1=17161/3080 @99=34 @100=17127 L34#1=35/17101; copyprop L10#12 off; reg dst$1 esi
int NColIsNoLoadDef(tagNCOLLIFETIME *life, unsigned position)
{
    Tuple *t = tlsContext.tuples[position];
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    tagSYM *sym = Read_sym(life);
    Tuple *dst;
    for (dst = t->dst; dst; dst = dst->next) {
        if (IsRegOrMem(dst)) {
            tagSYM *s = (tagSYM *)dst->field_24;
            if (s->home == sym->home && (s == sym || BytesOverlap(s, sym)))
                break;
        }
    }
    if (!dst)
        return 0;
    Tuple *src;
    for (src = t->src; src; src = src->next) {
        if ((1u << src->kind) & 6) {
            tagSYM *s = (tagSYM *)src->field_24;
            if (s == sym || (s->home == sym->home && BytesOverlap(s, sym)))
                break;
        }
    }
    if (src)
        return 0;
    if ((tagSYM *)dst->field_24 == sym)
        return 1;
    if (life->field_2c && SbvTestBit(life->field_2c, position))
        return 1;
    unsigned block = tlsContext.blockOf[position];
    if (SbvTestBit(tlsContext.blockData[block].live, sym->candidate))
        return 0;
    for (tagNCOLTUPNUMLIST *use = Read_field_14(life); use; use = use->next) {
        if (use->position == position)
            break;
        if (tlsContext.blockOf[use->position] == block)
            return 0;
    }
    return 1;
}
