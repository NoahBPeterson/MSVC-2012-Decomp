// Encoder: late intrinsic expansion and mainstream assembly generation.
#include "context.h"
#pragma once

__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

struct tagINSTR {
    int field_0;                                // +0
    tagINSTR *next;                             // +4
    int opcode;                                 // +8
    char pad_c[0x14];                           // +0xc
    unsigned short field_20;                    // +0x20
};

struct tagINSTRHEAD {
    char pad_0[0x1c];                           // +0
    tagINSTR *head;                             // +0x1c
};

struct tagFUNCINNER {
    tagINSTRHEAD *list;                         // +0
};

struct tagFUNC {
    char pad_0[8];                              // +0
    tagFUNCINNER *inner;                        // +8
    char pad_c[0x3c];                           // +0xc
    int field_48;                               // +0x48
};

void __fastcall EncExpandLateIntrins(tagFUNC *func);
