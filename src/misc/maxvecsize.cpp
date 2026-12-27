// Returns the maximum SIMD vector width in bytes based on target ISA flags.
#include "context.h"
struct tagMOD {
    char pad_00[0x363];
    unsigned char hasSse; // 0x363
    unsigned char hasAvx; // 0x364
};

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tlsContext.module) &State_850()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((decltype (tlsContext.module)&)state->module);
}

// @ 0x1004f480 forced counts entry=2322 fill L2=2316/6; speed off; reg _state$1#1 eax
int __fastcall MscGetMaximumVectorSize(int isFloat)
{
    if (isFloat)
        return State_850()->hasAvx ? 0x20 : 0x10;
    return State_850()->hasSse ? 0x10 : 0;
}
