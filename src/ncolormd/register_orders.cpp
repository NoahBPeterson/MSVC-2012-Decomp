// The orders in which the register allocator tries the registers, REG_NOREG at the end: NColMdGetRegOrder chooses the list
// by a value's type and size. Those of the general registers are made for each value (NColMdGetPrefRegOrder), out of the
// last two tables.
#include "registers.h"

extern const unsigned long g_10006020[];
extern const unsigned long g_10006080[];
extern const unsigned long g_10021c50[];
extern const unsigned long g_10005fb8[];
extern const unsigned long g_10021c08[];
extern const unsigned long g_10005f50[];
extern const unsigned long g_10005ee8[];
extern const unsigned long g_10021bc0[];
extern const unsigned long g_10005ea0[];
extern const unsigned long g_100060d0[];
extern const unsigned long g_10006150[];
extern const unsigned long g_1001d520[];
extern const unsigned long g_10002704[7], g_1000553c[8];

// Vector registers: 16-byte floats.
// @ 0x10006020 data
const unsigned long g_10006020[] = {
    REG_XMM0, REG_XMM1, REG_XMM2, REG_XMM3, REG_XMM4, REG_XMM5, REG_XMM6, REG_XMM7, REG_XMM8, REG_XMM9, REG_XMM10,
    REG_XMM11, REG_XMM12, REG_XMM13, REG_XMM14, REG_XMM15, REG_NOREG,
};

// Vector registers: 8-byte floats.
// @ 0x10006080 data
const unsigned long g_10006080[] = {
    REG_XMM0L, REG_XMM1L, REG_XMM2L, REG_XMM3L, REG_XMM4L, REG_XMM5L, REG_XMM6L, REG_XMM7L, REG_XMM8L, REG_XMM9L,
    REG_XMM10L, REG_XMM11L, REG_XMM12L, REG_XMM13L, REG_XMM14L, REG_XMM15L, REG_NOREG,
};

// Vector registers: 4-byte floats.
// @ 0x10021c50 data
const unsigned long g_10021c50[] = {
    REG_XMM0S, REG_XMM1S, REG_XMM2S, REG_XMM3S, REG_XMM4S, REG_XMM5S, REG_XMM6S, REG_XMM7S, REG_XMM8S, REG_XMM9S,
    REG_XMM10S, REG_XMM11S, REG_XMM12S, REG_XMM13S, REG_XMM14S, REG_XMM15S, REG_NOREG,
};

// Vector registers: 16-byte doubles.
// @ 0x10005fb8 data
const unsigned long g_10005fb8[] = {
    REG_DXMM0, REG_DXMM1, REG_DXMM2, REG_DXMM3, REG_DXMM4, REG_DXMM5, REG_DXMM6, REG_DXMM7, REG_DXMM8, REG_DXMM9,
    REG_DXMM10, REG_DXMM11, REG_DXMM12, REG_DXMM13, REG_DXMM14, REG_DXMM15, REG_NOREG,
};

// Vector registers: 8-byte doubles.
// @ 0x10021c08 data
const unsigned long g_10021c08[] = {
    REG_DXMM0L, REG_DXMM1L, REG_DXMM2L, REG_DXMM3L, REG_DXMM4L, REG_DXMM5L, REG_DXMM6L, REG_DXMM7L, REG_DXMM8L,
    REG_DXMM9L, REG_DXMM10L, REG_DXMM11L, REG_DXMM12L, REG_DXMM13L, REG_DXMM14L, REG_DXMM15L, REG_NOREG,
};

// Vector registers: 16-byte integers.
// @ 0x10005f50 data
const unsigned long g_10005f50[] = {
    REG_IXMM0, REG_IXMM1, REG_IXMM2, REG_IXMM3, REG_IXMM4, REG_IXMM5, REG_IXMM6, REG_IXMM7, REG_IXMM8, REG_IXMM9,
    REG_IXMM10, REG_IXMM11, REG_IXMM12, REG_IXMM13, REG_IXMM14, REG_IXMM15, REG_NOREG,
};

// Vector registers: 8-byte integers.
// @ 0x10005ee8 data
const unsigned long g_10005ee8[] = {
    REG_IXMM0L, REG_IXMM1L, REG_IXMM2L, REG_IXMM3L, REG_IXMM4L, REG_IXMM5L, REG_IXMM6L, REG_IXMM7L, REG_IXMM8L,
    REG_IXMM9L, REG_IXMM10L, REG_IXMM11L, REG_IXMM12L, REG_IXMM13L, REG_IXMM14L, REG_IXMM15L, REG_NOREG,
};

// Vector registers: 4-byte integers.
// @ 0x10021bc0 data
const unsigned long g_10021bc0[] = {
    REG_IXMM0S, REG_IXMM1S, REG_IXMM2S, REG_IXMM3S, REG_IXMM4S, REG_IXMM5S, REG_IXMM6S, REG_IXMM7S, REG_IXMM8S,
    REG_IXMM9S, REG_IXMM10S, REG_IXMM11S, REG_IXMM12S, REG_IXMM13S, REG_IXMM14S, REG_IXMM15S, REG_NOREG,
};

// 32-byte vectors of any kind.
// @ 0x10005ea0 data
const unsigned long g_10005ea0[] = {
    REG_YMM0, REG_YMM1, REG_YMM2, REG_YMM3, REG_YMM4, REG_YMM5, REG_YMM6, REG_YMM7, REG_YMM8, REG_YMM9, REG_YMM10,
    REG_YMM11, REG_YMM12, REG_YMM13, REG_YMM14, REG_YMM15, REG_NOREG,
};

// Scalar doubles.
// @ 0x100060d0 data
const unsigned long g_100060d0[] = {
    REG_FXMM0L, REG_FXMM1L, REG_FXMM2L, REG_FXMM3L, REG_FXMM4L, REG_FXMM5L, REG_FXMM6L, REG_FXMM7L, REG_FXMM8L,
    REG_FXMM9L, REG_FXMM10L, REG_FXMM11L, REG_FXMM12L, REG_FXMM13L, REG_FXMM14L, REG_FXMM15L, REG_NOREG,
};

// Scalar floats.
// @ 0x10006150 data
const unsigned long g_10006150[] = {
    REG_FXMM0S, REG_FXMM1S, REG_FXMM2S, REG_FXMM3S, REG_FXMM4S, REG_FXMM5S, REG_FXMM6S, REG_FXMM7S, REG_FXMM8S,
    REG_FXMM9S, REG_FXMM10S, REG_FXMM11S, REG_FXMM12S, REG_FXMM13S, REG_FXMM14S, REG_FXMM15S, REG_NOREG,
};

// Mmx registers.
// @ 0x1001d520 data
const unsigned long g_1001d520[] = {
    REG_MM0, REG_MM1, REG_MM2, REG_MM3, REG_MM4, REG_MM5, REG_MM6, REG_MM7, REG_NOREG,
};

// The registers with the short encodings.
// @ 0x10002704 data
const unsigned long g_10002704[7] = {
    REG_RAX, REG_RCX, REG_RDX, REG_RBX, REG_RDI, REG_RSI, REG_RBP,
};

// The ones that need a rex prefix.
// @ 0x1000553c data
const unsigned long g_1000553c[8] = {
    REG_R8, REG_R9, REG_R10, REG_R11, REG_R14, REG_R15, REG_R12, REG_R13,
};
