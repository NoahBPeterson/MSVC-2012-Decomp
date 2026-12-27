// Register arguments of the x64 calling convention: rcx, rdx, r8, r9.
#include "tuple.h"
#include "context.h"

// The index of the next free argument register, or -1.
// @ 0x10199060 exact
int LoFindArgReg()
{
    if (tlsContext.argRegisters < 4)
        return tlsContext.argRegisters++;
    return -1;
}
