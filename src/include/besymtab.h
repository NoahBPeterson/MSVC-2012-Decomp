// The symbols of the function that is being compiled.
#pragma once

struct tagBV;
struct tagSYM;
struct tagSYMPOOL;

struct tagBESYMTAB {
    unsigned long nextKey;                 // 0x0
    tagSYMPOOL **blocks;                   // 0x4: the pool of a symbol's number
    tagSYMPOOL **blocksEnd, **blocksLimit; // 0x8
    tagSYMPOOL *pools;                     // 0x10: all pools, a list
    tagSYMPOOL *lastPool;                  // 0x14
    tagSYMPOOL *framePool, *globalPool, *hashPool, *tempPool, *otherPool;  // 0x18: where the next symbol of each sort goes
    tagSYM *freeTemps, *freeFrame, *freeGlobals, *freeOther;               // 0x2c
    tagSYM *dummy;                         // 0x3c
    tagBV *frameKeys, *globalKeys;         // 0x40
    tagBV *staticSyms;                     // 0x48
};
