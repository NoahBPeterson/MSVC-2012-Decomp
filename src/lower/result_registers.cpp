// Which registers an instruction leaves its results in: cpuid (LoMdGetDstRegConstraint).
#include "registers.h"

extern const int g_1003f040[4];

// @ 0x1003f040 data
const int g_1003f040[4] = { REG_EAX, REG_EBX, REG_ECX, REG_EDX };
