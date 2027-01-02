// A stretch of code in which one value lives in one register.
#pragma once

#include "ncolranges.h"

struct tagNCOLLOAD;
struct tagSYM;

struct tagNCOLREGION {
    tagNCOLREGION *next;                   // 0x0
    tagNCOLREGION *shorter;                // 0x4: the tree of the regions of one register
    tagNCOLREGION *overlap;                // 0x8
    tagNCOLREGION *longer;                 // 0xc
    tagNCOLTUPRGN *ranges;                 // 0x10
    tagNCOLTUPNUMLIST *defs;               // 0x14
    tagNCOLTUPNUMLIST *uses;               // 0x18: sorted by position
    tagSYM *reg;                           // 0x1c
    tagNCOLLOAD *loads;                    // 0x20
    unsigned firstUse;                     // 0x24
    unsigned lastUse;                      // 0x28
    unsigned start;                        // 0x2c: from the first of the ranges
    unsigned end;                          // 0x30: to the last
    int weight;                            // 0x34: what it is worth to have the register
    unsigned flags;                        // 0x38
    int order;                             // 0x3c
};
