// The register allocation table.
#include "symbol.h"
#include <cstddef>
#include "context.h"

// One entry per register class; the flag at offset 9 says the register is in use.

// @ 0x101e40d0 exact
void __fastcall RegAllocate(unsigned long reg)
{
    tlsContext.registers[reg].used |= 0x10;
}
