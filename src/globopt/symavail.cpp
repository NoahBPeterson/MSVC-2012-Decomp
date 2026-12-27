// Whether a symbol's bit is set in the sparse bit vector of available symbols.
#include "context.h"
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;   // 0
    BitWord bits;             // 4
    tagSBV *next;             // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;             // 0
};

struct tagSYM {
    char pad_0[0x18];
    void *field_18;                 // 0x18
    void *field_1c;                 // 0x1c
    unsigned field_20;              // 0x20  (bit index)
};

// The node that holds the 64 bits from firstBit on; the list is sorted.
static __forceinline tagSBV *FindNode(tagBV *bv, unsigned long firstBit)
{
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= firstBit) {
            if (node->firstBit == firstBit)
                return node;
            return 0;
        }
    return 0;
}

// @ 0x10156d20 forced 0,1,4,5,2,3,6,7,9,10,11,13,12,8; shrinkwrap off
unsigned char __fastcall GoptIsSymAvail(tagSYM *sym)
{
    unsigned bit = sym->field_20;
    if (!sym->field_18) {
        tagSBV *node = FindNode(tlsContext.available, bit & ~63);
        if (node && (BIT_masks[bit & 63] & node->bits))
            return 1;
    }
    return 0;
}
