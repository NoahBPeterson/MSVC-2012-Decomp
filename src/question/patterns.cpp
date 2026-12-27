// The ways to compute `condition ? a : b` without a jump: setcc gives 0 or 1, sbb 0 or -1, and the rest makes a and b of it.
// QuesTrySetCCPattern, QuesTrySBBPattern and QuesTryCMovPattern compare what they cost.
#include "opcodes.h"

struct PatternChoice {
    unsigned short pattern;
    unsigned short exchange;        // a and b change places, and the condition is reversed
};

extern const unsigned char g_10006114[29][2];
extern const unsigned long g_10012710[29];
extern const PatternChoice g_100126d0[4][4];

// The cost of each, for speed and for size (there it is the bytes). 200: none.
// @ 0x10006114 data
const unsigned char g_10006114[29][2] = {
    { 200, 200 }, // 0
    { 4, 4 },     // 1: setcc - b
    { 4, 5 },     // 2: setcc - 1
    { 4, 5 },     // 3: setcc + 1
    { 4, 6 },     // 4: setcc + b
    { 8, 8 },     // 5: (setcc - 1) & b
    { 8, 8 },     // 6
    { 10, 10 },   // 7: ((setcc - 1) & (b - a)) + a
    { 6, 8 },     // 8: lea [b + setcc * (a - b)]
    { 10, 6 },    // 9
    { 4, 2 },     // 10: sbb
    { 4, 4 },     // 11: sbb + 1
    { 4, 4 },     // 12: -sbb
    { 5, 5 },     // 13: -sbb - 1
    { 5, 5 },     // 14: sbb + b
    { 5, 5 },     // 15: sbb & a
    { 7, 7 },     // 16: -sbb + b
    { 7, 7 },     // 17: ~sbb & b
    { 8, 8 },     // 18: (sbb & (a - b)) + b
    { 2, 3 },     // 19: the pieces: a constant or a register to load
    { 3, 4 },     // 20: the same for a byte
    { 2, 3 },     // 21: cmov
    { 10, 12 },   // 22
    { 2, 2 },     // 23: the compare that an equality does without
    { 3, 3 },     // 24: setcc alone
    { 2, 2 },     // 25: neg
    { 2, 3 },     // 26: the second operand of that compare
    { 2, 2 },     // 27: the constant 0
    { 200, 200 }, // 28
};

// The instruction that ends a pattern. OPCODE_COUNT: none, or one that the pattern's code names itself.
// @ 0x10012710 data
const unsigned long g_10012710[29] = {
    OPCODE_COUNT, // 0
    OP_sub,       // 1: setcc - b
    OP_sub,       // 2: setcc - 1
    OP_add,       // 3: setcc + 1
    OP_add,       // 4: setcc + b
    OP_and,       // 5: (setcc - 1) & b
    OPCODE_COUNT, // 6
    OPCODE_COUNT, // 7: ((setcc - 1) & (b - a)) + a
    OPCODE_COUNT, // 8: lea [b + setcc * (a - b)]
    OPCODE_COUNT, // 9
    OPCODE_COUNT, // 10: sbb
    OP_inc,       // 11: sbb + 1
    OP_neg,       // 12: -sbb
    OP_dec,       // 13: -sbb - 1
    OP_add,       // 14: sbb + b
    OP_and,       // 15: sbb & a
    OP_add,       // 16: -sbb + b
    OP_and,       // 17: ~sbb & b
    OPCODE_COUNT, // 18: (sbb & (a - b)) + b
    OPCODE_COUNT, // 19: the pieces: a constant or a register to load
    OPCODE_COUNT, // 20: the same for a byte
    OPCODE_COUNT, // 21: cmov
    OPCODE_COUNT, // 22
    OPCODE_COUNT, // 23: the compare that an equality does without
    OPCODE_COUNT, // 24: setcc alone
    OPCODE_COUNT, // 25: neg
    OPCODE_COUNT, // 26: the second operand of that compare
    OPCODE_COUNT, // 27: the constant 0
    OPCODE_COUNT, // 28
};

// The pattern for a and b from -1 to 2. 0: no special one.
// @ 0x100126d0 data
const PatternChoice g_100126d0[4][4] = {
    { { 0, 0 }, { 2, 1 }, { 0, 0 }, { 0, 0 } },  // a is -1
    { { 2, 0 }, { 0, 0 }, { 24, 1 }, { 0, 0 } }, // a is 0
    { { 0, 0 }, { 24, 0 }, { 0, 1 }, { 3, 1 } }, // a is 1
    { { 0, 0 }, { 0, 0 }, { 3, 0 }, { 0, 0 } },  // a is 2
};
