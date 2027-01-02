// Who uses what a tuple defines, in SSA form.
#pragma once

class Tuple;

struct SsaUse {
    Tuple **operand;                       // 0x0: where the instruction names the value
    Tuple *instr;                          // 0x4
};

// The uses of one definition; tlsContext.uses has one of these for each SSA number.
struct SsaDefUses {
    unsigned count;                        // 0x0
    unsigned capacity;                     // 0x4
    SsaUse *uses;                          // 0x8
};
