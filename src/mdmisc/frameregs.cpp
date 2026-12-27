// Frame-register and register-argument bookkeeping.
#include "context.h"

struct RegSym {
    char pad_0[0x20];
    int reg;                       // 0x20
};
struct tagFUNC {
    char pad_0[0x58];
    int field_58;                  // 0x58
    char pad_5c[0x74 - 0x5c];
    RegSym *frameReg1;             // 0x74
    char pad_78[4];
    RegSym *frameReg2;             // 0x7c
    char pad_80[0xe8 - 0x80];
    int field_e8;                  // 0xe8
};

int __fastcall MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg);

extern const unsigned long RegAttrib[];
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x1006bbd0 exact
unsigned long *__fastcall MdmRegArgInfoAlloc()
{
    const char *base = (const char *)RegAttrib;
    unsigned count = 1;
    for (unsigned off = 0x500; off <= 0x53c; off += 4)
        if ((*(const unsigned *)(base + off) & 3) == 1)
            ++count;
    for (unsigned off = 4; off <= 0x40; off += 4)
        if ((*(const unsigned *)(base + off) & 3) == 1)
            ++count;
    return (unsigned long *)getmem(0, count * 4);
}

void __fastcall MdmRegArgInfoClear();

void __fastcall MdmRegArgInfoRestore(unsigned long *regs);
