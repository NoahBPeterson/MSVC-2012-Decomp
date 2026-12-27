// Unwind metadata (unwindmd.obj).
#pragma once
#include "tuple.h"
#include "context.h"

struct tagFUNCLOC {
    Tuple *tuple;
    int field_4;
    int field_8;
    int segment;
    int field_10;
};
tagFUNCLOC *__fastcall UWGetFuncLoc(Tuple *t);

struct tagWRAPLST {
    tagWRAPLST *next;
    struct tagWRAPRGN *region;
};

struct tagWRAPRGN {
    char field_0[8];
    int field_8;
    int id;
    tagWRAPRGN *parent;
    tagWRAPLST *children;
    int field_18;
    tagFUNCLOC *start, *end;
    int field_24;
    long mask;
    unsigned short field_2c;
    unsigned char slots;
    char field_2f[5];
    struct tagUWLIST *codes;
    unsigned short *flatCodes;
    char field_3c[0x1c];
    unsigned char flags;
};

struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};

struct SegmentSymbol {
    char field_0[0x18];
    int offset;                                      // +0x18
    char field_1c[0x47 - 0x1c];
    unsigned char flags;
};
struct tagSEGDSCR {
    SegmentSymbol **primary;
    SegmentSymbol *symbol;
    tagFUNCLOC *base;
};

char *__fastcall getmem(unsigned pool, unsigned size);
