// The registers of the first four arguments, by place: integers and pointers; floating point; vectors.
#include "registers.h"

extern const int g_100068d8[4], g_100068e8[4], g_100068f8[4];

// @ 0x100068d8 data
const int g_100068d8[4] = {
    REG_RCX, REG_RDX, REG_R8, REG_R9,
};

// @ 0x100068e8 data
const int g_100068e8[4] = {
    REG_FXMM0L, REG_FXMM1L, REG_FXMM2L, REG_FXMM3L,
};

// @ 0x100068f8 data
const int g_100068f8[4] = {
    REG_XMM0, REG_XMM1, REG_XMM2, REG_XMM3,
};
