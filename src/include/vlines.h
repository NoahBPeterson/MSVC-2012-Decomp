// Line-number mapping and the source-file list (vlines.obj).
#include "context.h"
#pragma once

struct tagFILELIST {
    int field_0;
    int field_4;
    const unsigned short *filename;                 // +8
    int field_c;                                    // +0xc
};

// One stretch of virtual lines mapped to a run of physical lines.
struct tagLINERANGE {
    tagLINERANGE *next;                             // +0
    tagLINERANGE *prev;                             // +4
    unsigned start;                                 // +8  first virtual line
    unsigned end;                                   // +c  last virtual line
    unsigned physical;                              // +10 physical line of `start`
    unsigned short *filename;
    struct tagSOURCEHASH *sourceHash;
    struct InlinedFrame *frame;
    struct tagCANDIDATES *candidate;
};

tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long);
char *__fastcall getmem(unsigned int, unsigned int);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
