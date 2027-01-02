// Test whether a symbol has an induction-variable bit in the loop table.
#include "globopt.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct InductNode {
    unsigned key;                               // +0
    unsigned low;                               // +4
    unsigned high;                              // +8
    InductNode *next;                           // +0xc
};

struct InductTable {
    InductNode *head;                           // +0
};

extern const unsigned __int64 BIT_masks[];

// Previous attempt for 0x1010ff40 lives in src/globlopt/loptisinductionvariablesym.cpp (superseding this one).
unsigned char LoptIsInductionVariableSym(tagSYM *sym)
{
    unsigned idx = sym->flags_20;
    CContext *state = &tlsContext;
    __assume(state != 0);
    InductNode *node = ((InductTable *)state->tls_dd8c)->head;
    unsigned bucket = idx & 0xffffffc0;
    while (node && node->key < bucket)
        node = node->next;
    if (node) {
        if (node->key != bucket)
            return 0;
    } else {
        node = 0;
    }
    if (node) {
        unsigned __int64 mask = BIT_masks[idx & 63];
        _ReadWriteBarrier(); // Load both halves of the mask before the node bits.
        if (((unsigned)mask & node->low) | ((unsigned)(mask >> 32) & node->high))
            return 1;
    }
    return 0;
}
