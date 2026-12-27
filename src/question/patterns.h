#pragma once
// The ways to compute `condition ? a : b` without a jump, by number (patterns.cpp has the tables).
enum QUES_PATTERN {
    // 1 to 18 are whole patterns; the rest are pieces of one, which the first table prices.
    PIECE_LOAD = 19,                // a constant or a register to load
    PIECE_LOAD_BYTE = 20,           // the same for a byte
    PATTERN_CMOV = 21,
    PATTERN_LIMIT = 22,             // a way is only taken when it costs less than this
    PIECE_COMPARE = 23,             // the compare that an equality does without
    PIECE_NEG = 25,
    PIECE_COMPARE_OPERAND = 26,     // the second operand of that compare
    PIECE_ZERO = 27,                // the constant 0
    PATTERN_COUNT = 29
};

struct PatternChoice {
    unsigned short pattern;
    unsigned short exchange;        // a and b change places, and the condition is reversed
};

extern const unsigned char g_10006114[PATTERN_COUNT][2];    // what each costs, for speed and for size
extern const unsigned long g_10012710[PATTERN_COUNT];       // the opcode it ends with
extern const PatternChoice g_100126d0[4][4];                // the pattern of two values from -1 to 2
