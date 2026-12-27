#pragma once
// Which operands of a machine instruction have to be registers. The original's name of the table is not public. It is read by
// LoLegalize and what it calls, which copy an operand into a register where the instruction asks for one.
struct OperandRules {
    char kind;                  // 0: LoMdLegalizeSimpleInstr handles it; 2: a register in it may not be replaced by another
    char destination;           // must it be a register? 0 always, 3 never, others: LoMdDstMustBeReg
    char constantSource[3];     // the same for each source that is a constant (LoMdSrcMustBeReg):
    char source[3];             // and for any other: 0 always, 1 when the destination is none, 2 when the first source is
                                // none, 3 never, 4 when it is in memory, 5 by opcode, 6 when the second source is none
    char fixedRegisters;        // some operand has to be one certain register
    char destinations;
    signed char sources;        // -1: 2 for byte operands, 3 for others
};
extern const OperandRules g_10006908[];         // by opcode
