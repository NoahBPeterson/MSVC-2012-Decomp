// Emits a COFF WVM offset fixup for a symbol.
#include "context.h"
struct tagSYMBOL {
    char pad_00[0x34];
    unsigned char cls;     // 0x34
};

struct tagMOD {
    char pad_00[0x398];
    unsigned char flag0 : 1; // 0x398
};

void __fastcall coff_fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tlsContext.module) &State_850()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((decltype (tlsContext.module)&)state->module);
}
static __forceinline bool Flag0() { return State_850()->flag0; }

// @ 0x100c4ad0 forced 0,1,2,4,3; frame align pad
void __fastcall coff_fixWvmoffset(unsigned long, tagSYMBOL *sym, tagSYMBOL *, tagSYMBOL *, int flag)
{
    int type;
    if (!flag && sym->cls == 4)
        type = Flag0() ? 13 : 1;
    else
        type = 1;
    coff_fixup(0, sym, type);
}
