// Sparse bit vectors: a list of nodes with 64 bits each, and the place where a walk over the bits stands.
#pragma once

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                // 0x0: the number of this node's first bit
    union {                                // 0x4
        unsigned __int64 bits;
        struct { unsigned bitsLo, bitsHi; };
    };
    tagSBV *next;                          // 0xc
};

struct tagSBVNEXTPOS {
    tagSBV *node;                          // 0x0
    union {                                // 0x4: the bits of `node` that the walk has not reached
        unsigned __int64 remaining;
        struct { unsigned remainingLo, remainingHi; };
        unsigned remainingHalves[2];
    };
};
#pragma pack(pop)
