// Test whether a symbol has an induction-variable bit in the loop table.
#include "globopt.h"
#include "context.h"

// One 64-bit word of a sparse bit vector; the list is sorted by key.
#pragma pack(push, 4)
struct SbvNode {
    unsigned key;                               // +0
    unsigned __int64 bits;                      // +4
    SbvNode *next;                              // +0xc
};
#pragma pack(pop)

struct SparseBitVector {
    SbvNode *head;                              // +0
};

extern const unsigned __int64 BIT_masks[];

static __forceinline SbvNode *FindWord(SparseBitVector *vector, unsigned key)
{
    for (SbvNode *node = vector->head; node; node = node->next) {
        if (node->key >= key) {
            if (node->key == key)
                return node;
            return 0;
        }
    }
    return 0;
}

// @ 0x1010ff40 forced 0,3,4,1,2,5,6,8,9,10,11,12,7
unsigned char __fastcall LoptIsInductionVariableSym(tagSYM *sym)
{
    unsigned bit = sym->flags_20;
    CContext *state = &tlsContext;
    __assume(state != 0);                       // keeps the address of the state in a register of its own
    SbvNode *node = FindWord(((SparseBitVector *&)state->tls_dd8c), bit & ~63u);
    if (node && (BIT_masks[bit & 63] & node->bits))
        return 1;
    return 0;
}
