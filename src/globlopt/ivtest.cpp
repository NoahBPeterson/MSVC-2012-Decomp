// Testing whether a tuple defines an induction variable.
#include "bitvector.h"
#include "tuple.h"
#include "context.h"

extern const unsigned __int64 BIT_masks[];

struct IVSym {
    char field_0[0x20];
    unsigned bit;
};

// A sparse bit vector: 64 bits a node, sorted by the number of the first bit.
#pragma pack(push, 1)
#pragma pack(pop)

static __forceinline tagSBV *FindNode(tagBV *bv, unsigned bit)
{
    unsigned key = bit & ~0x3f;
    for (tagSBV *node = bv->head; node; node = node->next) {
        if (node->firstBit >= key) {
            if (node->firstBit == key)
                return node;
            return 0;
        }
    }
    return 0;
}

// Keeping the mask in a local gives the original's `and` for the kind test.
static __forceinline int IsSymKind(int kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1015f0b0 forced 0,1,4,2,3,6,7,9,10,11,12,13,5,8
unsigned char __fastcall LoptIsInductionVariable(Tuple *t)
{
    if (IsSymKind(t->kind)) {
        unsigned bit = ((IVSym *)t->sym)->bit;
        CContext *state = &tlsContext;
        __assume(state != 0);
        tagSBV *node = FindNode(state->tls_dd8c, bit);
        if (node && (BIT_masks[bit & 0x3f] & node->bits))
            return 1;
    }
    return 0;
}
