// The register allocation table.
#include <cstddef>
#include "context.h"

// One entry per register class; the flag at offset 9 says the register is in use.
struct tagSYM {
    unsigned char field_0[9];
    unsigned char used;
    unsigned char field_a[90];
};

// @ 0x101e40d0 exact
void __fastcall RegAllocate(unsigned long reg)
{
    tlsContext.registers[reg].used |= 0x10;
}
