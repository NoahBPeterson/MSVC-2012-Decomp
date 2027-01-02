#include <stdlib.h>
#include "interlockedcounter.h"

void *p2malloc(unsigned);
__declspec(noreturn) void __cdecl fatal(int, ...);
extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

extern InterlockedCounter<unsigned long> Key;

// @ 0x101a2970 exact
void *__cdecl undname_getmem(unsigned size)
{
    return p2malloc(size);
}

// @ 0x1019d840 exact
void __cdecl undname_freemem(void *memory)
{
    free(memory);
}

// Zero is reserved. Reject both an exhausted counter and the wrap to zero.
// @ 0x10116780 exact
unsigned long newkey()
{
    if (Key.value) {
        unsigned long next = _InterlockedIncrement((volatile long *)&Key.value);
        if (next)
            return next - 1;
    }
    fatal(0x37);
}
