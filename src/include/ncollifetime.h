// A lifetime of the register allocator: a symbol with everything that is known about its appearances.
#pragma once
#include "ncolranges.h"

struct tagBV;
struct tagNCOLLOAD;
struct tagNCOLREGION;
struct tagSYM;
class Tuple;

struct tagNCOLLIFETIME {
    tagNCOLLIFETIME *next;                 // 0x0
    tagSYM *sym;                           // 0x4
    tagNCOLREGION *regions;                // 0x8
    tagNCOLREGION *tree;                   // 0xc
    tagNCOLTUPRGN *ranges;                 // 0x10
    tagNCOLTUPNUMLIST *defs;               // 0x14
    tagNCOLTUPNUMLIST *uses;               // 0x18
    tagNCOLTUPNUMLIST *appears;            // 0x1c: definitions and uses
    tagBV *storedAt;                       // 0x20: the positions where a definition also goes to memory
    tagBV *needRegister;                   // 0x24: the uses that cannot be folded into an instruction
    tagBV *foldableDefs;                   // 0x28
    tagBV *noLoadDefs;                     // 0x2c: definitions of the whole register that need no load
    Tuple *memory;                         // 0x30: the operand it is loaded from
    tagNCOLLOAD *loads;                    // 0x34
    tagSYM *preferred;                     // 0x38: a register that would suit it
    tagNCOLTUPRGN *preferredRanges;        // 0x3c
    unsigned first, last;                  // 0x40: the positions of the first and the last appearance
    int priority;                          // 0x48
    unsigned flags;                        // 0x4c
    int registerClass;                     // 0x50
    unsigned preferencePosition;           // 0x54
    int field_58;
};
