// Structures used by mdmiscw.obj (the managed-code, MSIL back end of c2).
// These mirror the layouts the compiler uses; offsets are taken from the
// disassembly of the functions in src/mdmiscw/.
#pragma once
#include "symbol.h"

struct tagBV;
struct tagSYM;
struct tagSYMBOL;
struct tagCORSIG;
struct tagCILMETASCOPE;
struct tagOOHASH;

// A tuple in the managed back end. The common prefix matches Tuple in tuple.h.
struct MdTuple {
    void *vtable;                                   // +0
    MdTuple *next;                                  // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;
    unsigned char condition;                        // +0xf
    int type;                                       // +0x10 type word
    int field_14;                                   // +0x14
    MdTuple *prev;                                  // +0x18
    unsigned char field_1c;                         // +0x1c flags (bit 0x80)
    unsigned char field_1d;
    unsigned short field_1e;
    unsigned short line;                            // +0x20
    unsigned short field_22;
    int field_24;                                   // +0x24
    int field_28;
    int field_2c;
    MdTuple *src;                                   // +0x30
    MdTuple *dst;                                   // +0x34
    int field_38;
    int field_3c;
    char field_40[1];
};

// tagSYM is a managed-back-end symbol (local or parameter).

struct tagBV {
    int field_0;
    unsigned size;                                  // +4
};

struct tagOONODE {
    char gap[0x34];
    unsigned field_34;
};

struct tagWVMUNDOINFO {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    unsigned size;                                  // +0x1c
    unsigned flags;                                 // +0x1c
};

struct tagBLOCK {
    void *vtable;                                   // +0
    tagBLOCK *next;                                 // +4
    void *field_8;
    void *field_c;
    MdTuple *first;                                 // +0x10
    MdTuple *last;                                  // +0x14
    char gap[0xb0];
    int regpres;                                    // +0xc8 region selector
    char gap2[0x18];
    unsigned char high;                             // +0xe1
    tagBV *live;
    tagBV *liveOut;
};

struct tagBLK_REGPRES_DATA {
    char gap[4];
};

struct tagFUNC {
    void *vtable;                                   // +0
    tagBLOCK *first;                                // +4
    tagBLOCK *limit;                                // +8
    char gap[0x3c];
    int field_48;                                   // +0x4c
};

// tagSYMBOL is the front-end symbol used by the inlining and messaging code.
struct tagSYMBOL {
    char gap[0x3b];
    unsigned flags;                                 // +0x3b, bitfields 10, 17, 20
    char gap2[0x5c - 0x3f];
    unsigned flags2;                                // +0x5c
    char gap3[0x9e - 0x60];
    unsigned token;                                 // +0x9e
};
