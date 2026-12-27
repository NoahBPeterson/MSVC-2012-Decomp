// The register classes: which one a value belongs to, and the registers of each, which InitContextMembers copies into the
// thread's context. The lists end with REG_NOREG.
#include "registers.h"

extern const unsigned long IntRegOrder[];
extern const unsigned long FPRegOrder[];
extern const unsigned long MMXRegOrder[];
extern const unsigned long XMMXRegOrder[];
extern const unsigned long YMMXRegOrder[];
extern const int RegClass[16];
extern const unsigned long *const g_100015e4[REGCLASS_COUNT];
extern const unsigned g_10001604[REGCLASS_COUNT];

// @ 0x100068b8 data
const unsigned long IntRegOrder[] = {
    REG_RAX, REG_RCX, REG_RDX, REG_RSI, REG_RDI, REG_RBX, REG_RBP, REG_NOREG,
};

// @ 0x10006064 data
const unsigned long FPRegOrder[] = {
    REG_ST0, REG_ST1, REG_ST2, REG_ST3, REG_ST4, REG_ST5, REG_NOREG,
};

// @ 0x10005ffc data
const unsigned long MMXRegOrder[] = {
    REG_MM0, REG_MM1, REG_MM2, REG_MM3, REG_MM4, REG_MM5, REG_MM6, REG_MM7, REG_NOREG,
};

// @ 0x10005f94 data
const unsigned long XMMXRegOrder[] = {
    REG_XMM0, REG_XMM1, REG_XMM2, REG_XMM3, REG_XMM4, REG_XMM5, REG_XMM6, REG_XMM7, REG_NOREG,
};

// @ 0x10005f2c data
const unsigned long YMMXRegOrder[] = {
    REG_YMM0, REG_YMM1, REG_YMM2, REG_YMM3, REG_YMM4, REG_YMM5, REG_YMM6, REG_YMM7, REG_NOREG,
};

// By the base type of a value (TupleType).
// @ 0x10001670 data
const int RegClass[16] = {
    REGCLASS_NONE, REGCLASS_INT, REGCLASS_INT, REGCLASS_INT, REGCLASS_INT, REGCLASS_X87, REGCLASS_INT,
    REGCLASS_NONE, REGCLASS_NONE, REGCLASS_NONE, REGCLASS_NONE, REGCLASS_NONE, REGCLASS_YMM, REGCLASS_YMM,
    REGCLASS_YMM, REGCLASS_MMX,
};

// The registers of each class.
// @ 0x100015e4 data
const unsigned long *const g_100015e4[REGCLASS_COUNT] = {
    IntRegOrder, FPRegOrder, 0, 0, 0, MMXRegOrder, XMMXRegOrder, YMMXRegOrder,
};

// How many of them there are.
// @ 0x10001604 data
const unsigned g_10001604[REGCLASS_COUNT] = {
    7, 8, 0, 0, 0, 8, 16, 16,
};
