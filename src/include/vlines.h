// Line-number mapping and the source-file list (vlines.obj).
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

extern __declspec(thread) tagLINERANGE *tls_11538;  // head of the line map
extern __declspec(thread) tagLINERANGE *tls_1153c;  // tail of the line map
extern __declspec(thread) tagLINERANGE *tls_11540;  // last range looked up
extern __declspec(thread) unsigned tls_11548;       // highest virtual line
extern __declspec(thread) const unsigned short *volatile tls_1154c; // current source file
extern __declspec(thread) volatile int tls_11550;            // FILELIST field at +0xc

tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long);
char *__fastcall getmem(unsigned int, unsigned int);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
