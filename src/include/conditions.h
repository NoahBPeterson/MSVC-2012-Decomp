// The conditions of compares and jumps: as Tuple::condition holds them, and as the machine encodes them (the last four bits
// of jcc, setcc and cmovcc). The names are those of TupCCName and CondCodeName.
#ifndef CONDITIONS_H
#define CONDITIONS_H

// U: unsigned, or a floating-point compare. S, P and O: the flag is set; NS, NP and NO: it is not.
enum TupleCondition {
    CC_ILLEGAL, CC_EQ, CC_NE, CC_LT, CC_GT, CC_LE, CC_GE, CC_ULT, CC_UGT, CC_ULE, CC_UGE, CC_S, CC_NS, CC_P, CC_NP,
    CC_O, CC_NO,
    CC_COUNT
};

enum MachineCondition {
    MDCC_O, MDCC_NO, MDCC_B, MDCC_AE, MDCC_E, MDCC_NE, MDCC_BE, MDCC_A, MDCC_S, MDCC_NS, MDCC_P, MDCC_NP, MDCC_L,
    MDCC_GE, MDCC_LE, MDCC_G, MDCC_NONE,
    MDCC_COUNT
};

#endif
