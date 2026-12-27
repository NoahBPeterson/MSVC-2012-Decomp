// build: /O2
// Saving register-argument information into the caller's array.
#include "context.h"
extern const unsigned long RegAttrib[];

// One of the 0x64-byte slots of the register table.
struct RegTableEntry {
    unsigned char field_0[9];
    unsigned char used;
    unsigned char field_a[90];
};

struct tagSYM {
    unsigned char field_0[0x20];
    int field_20;
};
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);

// @ 0x1006cef0 exact
void __fastcall MdmRegArgInfoClear()
{
    for (unsigned i = 320; i <= 335; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            RegTableEntry *table = ((RegTableEntry *&)tlsContext.registers);
            table[MscGetCorrespondingXMMRegister((tagSYM *)(table + i), 1)->field_20].used &= ~0x10;
        }
    }
    for (unsigned i = 1; i <= 16; i++) {
        if ((RegAttrib[i] & 3) == 1)
            ((RegTableEntry *&)tlsContext.registers)[i].used &= ~0x10;
    }
}

// The original counts in memory and keeps no index: a plain counter becomes a pointer that steps through the array.
// @ 0x1006caa0 forced 0,1,2,4,5,6,7,9,10,8,3; prio _regs$1 last; reg _regs$1 ecx
void __fastcall MdmRegArgInfoSave(unsigned long *regs)
{
    volatile int count = 0;

    for (unsigned i = 320; i <= 335; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            RegTableEntry *table = ((RegTableEntry *&)tlsContext.registers);
            int reg = MscGetCorrespondingXMMRegister((tagSYM *)(table + i), 1)->field_20;
            if (table[reg].used & 0x10) {
                int n = count + 1;
                regs[n - 1] = reg;
                count = n;
            }
        }
    }

    for (unsigned i = 1; i <= 16; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            if (((RegTableEntry *&)tlsContext.registers)[i].used & 0x10) {
                int n = count + 1;
                regs[n - 1] = i;
                count = n;
            }
        }
    }
    regs[count] = 0;
}
