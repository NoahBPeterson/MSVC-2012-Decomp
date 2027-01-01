// tagLOOP: a loop of the flow graph, with its place in the nest of loops, and what the unroller knows about it.
//
// The same bytes can have several names, for what the files that use them call them, or for the types they are read as: each such place
// is a union. field_ and the offset is one whose meaning is not known.
#pragma once

class Tuple;
struct tagBLOCK;
struct tagBV;
struct tagFUNC;
struct tagTUPLIST;
struct Reduction;

// A list of blocks: of a loop, those it leaves through.
struct tagBLOCKLIST {
    tagBLOCK *block;                                               // 0x0
    tagBLOCKLIST *next;                                            // 0x4
};

// An induction variable of a loop besides the primary one.
struct tagSEC {
    union { Tuple *iv, *variable; int field_0; };                  // 0x0
    union { Tuple *step, *stride; };                               // 0x4
    union { Tuple *stride_8, *instr; int field_8; unsigned field_8_u; };  // 0x8
    union { int dominates, before, field_c; unsigned field_c_u; };  // 0xc
    union { int postDominates, field_10; unsigned field_10_u; };   // 0x10
    tagSEC *next;                                                  // 0x14
};

// What the unroller knows about a loop: its primary induction variable, and how often it runs.
struct tagLUR {
    int field_0;                                                   // 0x0
    int field_4;                                                   // 0x4
    int field_8;                                                   // 0x8
    int field_c;                                                   // 0xc
    union { int peeled, factor; };                                 // 0x10
    union { int unrolled, remainder; };                            // 0x14
    int field_18[6];                                               // 0x18
    union { __int64 count; int field_30; };                        // 0x30
    union { Tuple *first, *initial, *init, *lower, *initialValue, *field_38; };  // 0x38
    union { Tuple *firstBase, *start; int field_3c; };             // 0x3c
    union { Tuple *limit, *final, *upper, *field_40; };            // 0x40
    union { Tuple *step, *stride, *primary, *field_44; };          // 0x44
    union { Tuple *iv, *variable, *induction; };                   // 0x48
    union { Tuple *increment, *stride_4c, *field_4c; };            // 0x4c
    union { Tuple *copy, *increment_50; int field_50; };           // 0x50
    int field_54;                                                  // 0x54
    Reduction *reductions;                                         // 0x58
    tagTUPLIST *modified;                                          // 0x5c: the instructions that change a variable of the loop
};

struct tagLOOP {
    union { tagLOOP *next; int field_0; };                         // 0x0
    union { tagLOOP *child, *inner, *nested, *children; int field_4; };  // 0x4: the first loop inside this one
    union { tagLOOP *parent, *outer; int field_8; };               // 0x8
    union { tagBLOCK *landingPad, *field_c; int field_c_int; };    // 0xc: set by LgMakeLandingPad1
    union { tagBLOCK *preheader, *entry, *field_10; tagFUNC *func; void *field_10_void; int field_10_int; };  // 0x10
    union { tagBLOCK *head, *header, *first, *firstBlock, *field_14; };  // 0x14
    union { tagBLOCK *tail, *last, *latch, *lastBlock, *end, *field_18; void *field_18_void; };  // 0x18
    union { tagBLOCK *sinkPad, *field_1c; int field_1c_int; };     // 0x1c: behind the loop, set by LgMakeSinkPad1
    int field_20;                                                  // 0x20
    union { tagBLOCKLIST *exits, *edges; void *blocks; };          // 0x24
    union { Tuple *count; int isCounted, field_28; };              // 0x28
    union { Tuple *compare, *exitTest, *branch; void *countCmp; int field_2c; };  // 0x2c
    union { Tuple *chain, *subsumeInfo; tagLOOP *link; void *subsume; int hasCount; };  // 0x30
    union { tagBV *constants, *regConst, *invariant; int field_34; };  // 0x34
    tagBV *field_38;                                               // 0x38
    union { Tuple *chain_3c; void *field_3c; };                    // 0x3c
    union { tagLUR *lur, *info, *unroll; void *ivs_void; };        // 0x40
    union { tagSEC *secondary, *secondaryIvs, *ivs; int field_44; };  // 0x44
    union { Tuple *bound, *limit; int field_48; };                 // 0x48
    union {  // 0x4c
        unsigned flags;
        unsigned char flags_4c, flags_u8, field_4c;
        int flags_int;
        struct { unsigned : 1; unsigned guarded : 1; unsigned field_4c_2 : 30; };
    };
};
