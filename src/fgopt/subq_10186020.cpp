// Deciding whether the flag reader after a compare can be inverted, and to which opcode.
// build: /Oy
#include "tuple.h"

extern const long long Opcode_dope[];

static __forceinline unsigned long OpcodeOf(const Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}

// @ 0x10186020 forced 0,2,3,4,5,6,7,8,9,10,11,13,84,14,15,16,12,1,83/17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82
int __fastcall FgCheckConditionalInversion(Tuple *t, unsigned long *newOp)
{
    unsigned op;
    unsigned char kind = t->kind;

    if (kind == KIND_LABEL)
        return 0;
    if (kind == 0xe || kind == 0x19 || kind == 0xf || kind == 0x18 || kind == 0x13)
        return 1;
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    op = OpcodeOf(t);
    if (op == 0 || op >= 0x4f5)
        return 0;
    if ((Opcode_dope[OpcodeOf(t)] & 4) == 0)
        return (Opcode_dope[OpcodeOf(t)] & 2) != 0;
    if (kind == 0x11) {
        if (t->condSetterList != 0)
            return 3;
        if (op == 0x54d)
            return 3;
        if (op <= 0x5bb)
            return 1;
        if (op >= 0x71d)
            return 1;
        if (op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af)
            return 3;
        return 1;
    }
    if (op == 0x21b || op == 2)
        return 2;
    switch (OpcodeOf(t)) {
    case 0x26: *newOp = 0x27; return 2;
    case 0x22:
    case 0x23: *newOp = 0x23; return 2;
    case 0x24:
    case 0x25: *newOp = 0x25; return 2;
    case 0x27: *newOp = 0x26; return 2;
    case 0x28:
    case 0x29: *newOp = 0x29; return 2;
    case 0x2a:
    case 0x2b: *newOp = 0x2a; return 2;
    case 0x2c: *newOp = 0x2d; return 2;
    case 0x2d: *newOp = 0x2c; return 2;
    case 0x2e: *newOp = 0x2f; return 2;
    case 0x2f: *newOp = 0x2e; return 2;
    case 0x30:
    case 0x31: *newOp = 0x31; return 2;
    case 0x8c: *newOp = 0x8f; return 2;
    case 0x92: *newOp = 0x93; return 2;
    case 0x91: *newOp = 0x8e; return 2;
    case 0x8f: *newOp = 0x8c; return 2;
    case 0x8e: *newOp = 0x91; return 2;
    case 0x8d: *newOp = 0x90; return 2;
    case 0x93: *newOp = 0x92; return 2;
    case 0x90: *newOp = 0x8d; return 2;
    case 0x12b: *newOp = 0x12a; return 2;
    case 0x278: *newOp = 0x279; return 2;
    case 0x27b: *newOp = 0x27a; return 2;
    case 0x277: *newOp = 0x276; return 2;
    case 0x276: *newOp = 0x277; return 2;
    case 0x12a: *newOp = 0x12b; return 2;
    case 0x279: *newOp = 0x278; return 2;
    case 0x282: *newOp = 0x283; return 2;
    case 0x283: *newOp = 0x282; return 2;
    case 0x284: *newOp = 0x285; return 2;
    case 0x285: *newOp = 0x284; return 2;
    case 0x27a: *newOp = 0x27b; return 2;
    case 0x27c: *newOp = 0x27d; return 2;
    case 0x27d: *newOp = 0x27c; return 2;
    case 0x27e: *newOp = 0x27f; return 2;
    case 0x27f: *newOp = 0x27e; return 2;
    case 0x280: *newOp = 0x281; return 2;
    case 0x281: *newOp = 0x280; return 2;
    }
    return 0;
}
