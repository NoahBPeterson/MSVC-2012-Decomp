// The fused multiply-adds of one number. Nothing in the finished compiler reads this list.
#include "opcodes.h"

extern const int g_100211a4[8];

// @ 0x100211a4 data
const int g_100211a4[8] = {
    OP_vfmaddss, OP_vfmsubss, OP_vfnmaddss, OP_vfnmsubss,
    OP_vfmaddsd, OP_vfmsubsd, OP_vfnmaddsd, OP_vfnmsubsd,
};
