// What is known about the conditions of a tuple.
#include "conditions.h"

extern const char *const TupCCName[CC_COUNT], *const g_1001dab8[CC_COUNT];
extern const int TupCCEncode[CC_COUNT];
extern const unsigned char TupCCInverse[CC_COUNT], TupCCUnsigned[CC_COUNT], TupCCReverse[CC_COUNT], TupCCSigned[CC_COUNT];
extern const unsigned long TupCCChain[CC_COUNT], TupCCExclude[CC_COUNT];

// @ 0x1001d6f8 data
const char *const TupCCName[CC_COUNT] = {
    "ILLEGAL", "EQ", "NE", "LT", "GT", "LE", "GE", "ULT", "UGT", "ULE", "UGE", "S", "NS", "P", "NP", "O", "NO",
};

// The machine's condition for each.
// @ 0x10002668 data
const int TupCCEncode[CC_COUNT] = {
    MDCC_NONE, // ILLEGAL
    MDCC_E,    // EQ
    MDCC_NE,   // NE
    MDCC_L,    // LT
    MDCC_G,    // GT
    MDCC_LE,   // LE
    MDCC_GE,   // GE
    MDCC_B,    // ULT
    MDCC_A,    // UGT
    MDCC_BE,   // ULE
    MDCC_AE,   // UGE
    MDCC_S,    // S
    MDCC_NS,   // NS
    MDCC_P,    // P
    MDCC_NP,   // NP
    MDCC_O,    // O
    MDCC_NO,   // NO
};

// The conditions that hold whenever this one does: a second jump on one of them is taken too.
// @ 0x100026c0 data
const unsigned long TupCCChain[CC_COUNT] = {
    0,                                                                // ILLEGAL
    1 << CC_EQ | 1 << CC_LE | 1 << CC_GE | 1 << CC_ULE | 1 << CC_UGE, // EQ
    1 << CC_NE,                                                       // NE
    1 << CC_NE | 1 << CC_LT | 1 << CC_LE,                             // LT
    1 << CC_NE | 1 << CC_GT | 1 << CC_GE,                             // GT
    1 << CC_LE,                                                       // LE
    1 << CC_GE,                                                       // GE
    1 << CC_NE | 1 << CC_ULT | 1 << CC_ULE,                           // ULT
    1 << CC_NE | 1 << CC_UGT | 1 << CC_UGE,                           // UGT
    1 << CC_ULE,                                                      // ULE
    1 << CC_UGE,                                                      // UGE
    1 << CC_S,                                                        // S
    1 << CC_NS,                                                       // NS
    1 << CC_P,                                                        // P
    1 << CC_NP,                                                       // NP
    1 << CC_O,                                                        // O
    1 << CC_NO,                                                       // NO
};

// The conditions that cannot hold together with this one.
// @ 0x10002720 data
const unsigned long TupCCExclude[CC_COUNT] = {
    0,                                                                // ILLEGAL
    1 << CC_NE | 1 << CC_LT | 1 << CC_GT | 1 << CC_ULT | 1 << CC_UGT, // EQ
    1 << CC_EQ,                                                       // NE
    1 << CC_EQ | 1 << CC_GT | 1 << CC_GE,                             // LT
    1 << CC_EQ | 1 << CC_LT | 1 << CC_LE,                             // GT
    1 << CC_GT,                                                       // LE
    1 << CC_LT,                                                       // GE
    1 << CC_EQ | 1 << CC_UGT | 1 << CC_UGE,                           // ULT
    1 << CC_EQ | 1 << CC_ULT | 1 << CC_ULE,                           // UGT
    1 << CC_UGT,                                                      // ULE
    1 << CC_ULT,                                                      // UGE
    1 << CC_NS,                                                       // S
    1 << CC_S,                                                        // NS
    1 << CC_NP,                                                       // P
    1 << CC_P,                                                        // NP
    1 << CC_NO,                                                       // O
    1 << CC_O,                                                        // NO
};

// The condition that holds when this one does not.
// @ 0x100025a4 data
const unsigned char TupCCInverse[CC_COUNT] = {
    CC_ILLEGAL, // ILLEGAL
    CC_NE,      // EQ
    CC_EQ,      // NE
    CC_GE,      // LT
    CC_LE,      // GT
    CC_GT,      // LE
    CC_LT,      // GE
    CC_UGE,     // ULT
    CC_ULE,     // UGT
    CC_UGT,     // ULE
    CC_ULT,     // UGE
    CC_NS,      // S
    CC_S,       // NS
    CC_NP,      // P
    CC_P,       // NP
    CC_NO,      // O
    CC_O,       // NO
};

// The same compare for unsigned operands.
// @ 0x100025fc data
const unsigned char TupCCUnsigned[CC_COUNT] = {
    CC_ILLEGAL, // ILLEGAL
    CC_EQ,      // EQ
    CC_NE,      // NE
    CC_ULT,     // LT
    CC_UGT,     // GT
    CC_ULE,     // LE
    CC_UGE,     // GE
    CC_ULT,     // ULT
    CC_UGT,     // UGT
    CC_ULE,     // ULE
    CC_UGE,     // UGE
    CC_ILLEGAL, // S
    CC_ILLEGAL, // NS
    CC_ILLEGAL, // P
    CC_ILLEGAL, // NP
    CC_ILLEGAL, // O
    CC_ILLEGAL, // NO
};

// The condition after the operands have changed places.
// @ 0x10002654 data
const unsigned char TupCCReverse[CC_COUNT] = {
    CC_ILLEGAL, // ILLEGAL
    CC_EQ,      // EQ
    CC_NE,      // NE
    CC_GT,      // LT
    CC_LT,      // GT
    CC_GE,      // LE
    CC_LE,      // GE
    CC_UGT,     // ULT
    CC_ULT,     // UGT
    CC_UGE,     // ULE
    CC_ULE,     // UGE
    CC_ILLEGAL, // S
    CC_ILLEGAL, // NS
    CC_ILLEGAL, // P
    CC_ILLEGAL, // NP
    CC_ILLEGAL, // O
    CC_ILLEGAL, // NO
};

// The same compare for signed operands.
// @ 0x100026ac data
const unsigned char TupCCSigned[CC_COUNT] = {
    CC_ILLEGAL, // ILLEGAL
    CC_EQ,      // EQ
    CC_NE,      // NE
    CC_LT,      // LT
    CC_GT,      // GT
    CC_LE,      // LE
    CC_GE,      // GE
    CC_LT,      // ULT
    CC_GT,      // UGT
    CC_LE,      // ULE
    CC_GE,      // UGE
    CC_ILLEGAL, // S
    CC_ILLEGAL, // NS
    CC_ILLEGAL, // P
    CC_ILLEGAL, // NP
    CC_ILLEGAL, // O
    CC_ILLEGAL, // NO
};

// The same names once more, for the files of the vectoriser.
// @ 0x1001dab8 data
const char *const g_1001dab8[CC_COUNT] = {
    "ILLEGAL", "EQ", "NE", "LT", "GT", "LE", "GE", "ULT", "UGT", "ULE", "UGE", "S", "NS", "P", "NP", "O", "NO",
};
