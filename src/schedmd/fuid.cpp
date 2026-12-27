// Look up the instruction's unit mask and return the first matching unit.
#include "tuple.h"
#include "context.h"

struct OpInfo {
    int field_0;
    int field_4;
    unsigned unitMask;
};

extern const unsigned g_10016338[2][5];

static __forceinline unsigned unitMask(unsigned opcode)
{
    if (opcode >= 0x4f5)
        return 0;
    // Keep the thread state in a register of its own before loading the opcode table.
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((OpInfo *&)state->opInfo)[opcode].unitMask;
}

// @ 0x100e47b0 forced 0,1,2,4,5,6,9,7,8,10,11,3
int __fastcall SchmdInstrFuncUnitID(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (!opcode || opcode >= 0x4f5)
        return 0;

    // The lookup checks the opcode again, as it does before inlining.
    unsigned bits = unitMask(t->opcode);
    const unsigned *masks = g_10016338[tlsContext.tls_11c48];
    for (int unit = 0; unit < 5; ++unit, ++masks) {
        if (*masks & bits)
            return unit;
    }
    return 0;
}
