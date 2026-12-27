// Setting the symbol a register holds, and finding it again.
#include "regasg.h"
#include "context.h"

// @ 0x101e3000 exact
tagSYM *__fastcall RegAssigned(unsigned long reg, tagSYM *sym)
{
    tlsContext.regmap[reg] = sym;
    RegAllocate(reg);
    ((REGTEMP *&)tlsContext.registers)[reg].field_3c = 0x1000000;
    return (tagSYM *)&((REGTEMP *&)tlsContext.registers)[reg];
}

// Walk the order in which registers are handed out; the table starts at address zero in this old code.
// @ 0x101e39e0 exact
tagSYM *__fastcall RegFindAssignedReg(tagSYM *sym)
{
    unsigned *order = (unsigned *)0;
    unsigned reg = *order;
    for (;;) {
        if (!reg)
            break;
        ++order;
        if (tlsContext.regmap[reg] == sym)
            return (tagSYM *)((char *)((REGTEMP *&)tlsContext.registers) + reg * 0x64);
        reg = *order;
    }
    return (tagSYM *)((REGTEMP *&)tlsContext.registers);
}
