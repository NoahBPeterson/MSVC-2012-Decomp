// The conditions of the machine: how they are written, and the flags and instructions that belong to each.
#include "conditions.h"
#include "opcodes.h"
#include "registers.h"

extern const char *const CondCodeName[MDCC_COUNT];
extern const unsigned char MdCCToCC[MDCC_COUNT];
extern const unsigned long MdCCToReg[MDCC_COUNT], MdCCToSetccInstr[MDCC_COUNT], MdCCToCMovccInstr[MDCC_COUNT];

// @ 0x10022320 data
const char *const CondCodeName[MDCC_COUNT] = {
    "o", "no", "b", "ae", "e", "ne", "be", "a", "s", "ns", "p", "np", "l", "ge", "le", "g", "xx",
};

// The flags that the condition reads.
// @ 0x100125f8 data
const unsigned long MdCCToReg[MDCC_COUNT] = {
    REG_CC_OF,  // o
    REG_CC_OF,  // no
    REG_CC_CF,  // b
    REG_CC_CF,  // ae
    REG_CC_ZF,  // e
    REG_CC_ZF,  // ne
    REG_CC_ZC,  // be
    REG_CC_ZC,  // a
    REG_CC_SF,  // s
    REG_CC_SF,  // ns
    REG_CC_PF,  // p
    REG_CC_PF,  // np
    REG_CC_SO,  // l
    REG_CC_SO,  // ge
    REG_CC_SOZ, // le
    REG_CC_SOZ, // g
    REG_NOREG,  // xx
};

// @ 0x10012640 data
const unsigned long MdCCToSetccInstr[MDCC_COUNT] = {
    OP_seto, OP_setno, OP_setb, OP_setae, OP_sete, OP_setne, OP_setbe, OP_seta, OP_sets, OP_setns, OP_setp,
    OP_setnp, OP_setl, OP_setge, OP_setle, OP_setg, OPCODE_COUNT,
};

// @ 0x10012688 data
const unsigned long MdCCToCMovccInstr[MDCC_COUNT] = {
    OP_cmovo, OP_cmovno, OP_cmovb, OP_cmovae, OP_cmove, OP_cmovne, OP_cmovbe, OP_cmova, OP_cmovs, OP_cmovns,
    OP_cmovp, OP_cmovnp, OP_cmovl, OP_cmovge, OP_cmovle, OP_cmovg, OPCODE_COUNT,
};

// The tuple's condition for each: TupCCEncode the other way.
// @ 0x10021c98 data
const unsigned char MdCCToCC[MDCC_COUNT] = {
    CC_O,       // o
    CC_NO,      // no
    CC_ULT,     // b
    CC_UGE,     // ae
    CC_EQ,      // e
    CC_NE,      // ne
    CC_ULE,     // be
    CC_UGT,     // a
    CC_S,       // s
    CC_NS,      // ns
    CC_P,       // p
    CC_NP,      // np
    CC_LT,      // l
    CC_GE,      // ge
    CC_LE,      // le
    CC_GT,      // g
    CC_ILLEGAL, // xx
};
