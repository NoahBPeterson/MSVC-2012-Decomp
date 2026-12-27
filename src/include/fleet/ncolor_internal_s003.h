// src/include/ncolor_internal.h as fleet session s003 wrote it; its files build with this one
// Types and routines shared by the new register allocator's source files. The offsets are read off the code of
// 17.00.61030; a function that shows a new one should say so.
#pragma once
#include "fleet/tuple_s003.h"

// A sparse bit vector: a chain of 64-bit nodes.
struct tagBV {
    void *nodes;                                    // 0x0
    signed char width;                              // 0x4
};

// The cursor SbvNextEx advances.
struct tagSBVNEXTPOS {
    void *node;                                     // 0x0
    unsigned bits0;                                 // 0x4
    unsigned bits1;                                 // 0x8
};

enum tagMEMPOOL { MP_8 = 8, MP_9 = 9, MP_16 = 16, MP_64 = 64 };

// bitvect.obj
void SbvFree(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned long SbvCount(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvFreeNode(tagBV *, void *);
tagBV *BvAllocPbv(tagMEMPOOL);

// A trace: a set of blocks that share a register allocation.
union tagNCOLTRACE {
    tagBV *blocks;                                  // 0x0
    tagNCOLTRACE *next;                             // reused when the trace is on the free list
};

// A basic block. Only the fields the allocator reads are named.
struct tagBLOCK {
    char pad[0xb8];
    unsigned cluster;                               // 0xb8
};

// What the allocator keeps for a block (tlsContext.blockData).
struct tagNCOLBLOCKDATA {
    int field_0;
    int field_4;
    int field_8;                                    // the register holding a value, or 0
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    union {
        tagNCOLTRACE *trace;                        // 0x30
        tagNCOLTRACE *nextTrace;
    };
};

// Lifetime ranges and the allocator's symbols and functions are defined in the files that use them.
struct tagNCOLLIFETIME;
struct tagSYM;
struct tagFUNC;

// traces.cpp
tagNCOLTRACE *NColNewTrace();
void NColFreeTrace(tagNCOLTRACE *);
void NColSetBlockTrace(tagNCOLTRACE *, int);
