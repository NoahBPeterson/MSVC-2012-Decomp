#include "storage.h"
#include <intrin.h>
#include "accessors.h"
#include "context.h"

CHECKED_READ(head)
CHECKED_READ(firstBit)

#pragma intrinsic(_BitScanForward, _ReadWriteBarrier)

extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
struct tagFBVNEXTPOS {
    BitWord *word;
    BitWord remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)

union ScanWord {
    BitWord bits;
    struct { unsigned long low, high; } halves;
};
#pragma pack(push, 4)
#pragma pack(pop)

static __forceinline unsigned long nextSetPos(BitWord bits)
{
    unsigned long word = (unsigned long)bits;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long bit;
    if (_BitScanForward(&bit, word))
        return bit + base;
    return ~0UL;
}

// A new scan or one advance loads a single node. On an empty word
// the bit scan returns the sentinel without adding a node base.
// @ 0x100d8c80 forced 0,3,8,11,12,14,1,7,9,10,4,6,5,15,2,13; speed on; reg t216 ecx
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    BitWord bits = pos->remaining;
    _ReadWriteBarrier();
    unsigned long low = (unsigned long)bits, high = (unsigned long)(bits >> 32);
    unsigned long bit, word;
    if (low) {
        bit = 0;
        word = low;
    } else {
        bit = 32;
        word = high;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word)) {
        offset += bit;
        __assume(offset < 64);
        bit = pos->node->firstBit;
        bit += offset;
        pos->remaining = bits & BIT_clear_masks[bit & 63];
    } else
        bit = ~0UL;
    return bit;
}

// The accessors keep each read of the node apart; the test for null compares with the register that holds zero.
static __forceinline tagSBV *NodeOf(CContext *state)
{
    tagSBV *node = state->tls_b9b4;
    __assume(state != 0);
    return node;
}
static __forceinline bool HasNode(CContext *state)
{
    __assume(state != 0);
    return state->tls_b9b4 != 0;
}

// Read the upper half only if the lower one is zero.
// @ 0x100e28f0 forced 0,3,8,10,11,13,14,15,16,1,7,4,6,5,9,2,12
unsigned long SbvNext(tagBV *bv)
{
    if (bv) {
        tlsContext.tls_b9b4 = bv->head;
        if (HasNode(&tlsContext))
            (*(ScanWord *)tlsContext.tls_b9b8).bits = NodeOf(&tlsContext)->bits;
        else
            (*(ScanWord *)tlsContext.tls_b9b8).bits = 0;
    } else if (!(*(ScanWord *)tlsContext.tls_b9b8).bits) {
        if (!tlsContext.tls_b9b4)
            return ~0UL;
        _ReadWriteBarrier();
        tlsContext.tls_b9b4 = tlsContext.tls_b9b4->next;
        if (!NodeOf(&tlsContext))
            return ~0UL;
        (*(ScanWord *)tlsContext.tls_b9b8).bits = NodeOf(&tlsContext)->bits;
    }
    unsigned long word = (*(ScanWord *)tlsContext.tls_b9b8).halves.low;
    unsigned long bit = 0;
    if (!word) {
        word = (*(ScanWord *)tlsContext.tls_b9b8).halves.high;
        bit = 32;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word))
        bit += offset;
    else
        bit = ~0UL;
    if (bit != ~0UL) {
        bit += Read_firstBit(tlsContext.tls_b9b4);
        (*(ScanWord *)tlsContext.tls_b9b8).bits &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// @ 0x10084510 forced 0,1,2,8,9,11,12,14,16,17,18,10,3,4,7,5,6,13,15; order 1 8 < 7
unsigned long FbvNextEx(tagBV *bv, tagFBVNEXTPOS *pos)
{
    if (bv) {
        pos->vector = bv;
        pos->word = bv->words;
        pos->remaining = *pos->word;
        pos->index = 0;
    }
    if (!pos->remaining) {
        unsigned count = pos->vector->bitCount;
        do {
            if (++pos->index * 64 >= count)
                return ~0UL;
            pos->remaining = *++pos->word;
        } while (!pos->remaining);
    }
    ScanWord *scan = (ScanWord *)&pos->remaining;
    unsigned long bit = 0, word;
    if (scan->halves.low) {
        _ReadWriteBarrier();
        word = scan->halves.low;
    } else {
        word = scan->halves.high;
        bit = 32;
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word))
        bit += offset;
    else
        bit = ~0UL;
    if (bit == ~0UL)
        return ~0UL;
    bit += pos->index * 64;
    if (bit >= pos->vector->bitCount)
        return ~0UL;
    BitWord mask = BIT_clear_masks[bit & 63];
    __assume(mask != 0);
    pos->remaining &= mask;
    return bit;
}
