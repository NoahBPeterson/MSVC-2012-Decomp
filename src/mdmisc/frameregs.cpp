// Frame-register and register-argument bookkeeping.
#include "func.h"
#include "context.h"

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

