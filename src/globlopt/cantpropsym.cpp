// Whether a symbol may not be copied into, from the compiler's bit vector of such symbols.
#include "tuple.h"
#include "context.h"

struct tagBV;
struct tagSYM {
    char pad_0[0x20];
    unsigned field_20;                             // 0x20
};

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x10199ef0 exact
unsigned char __fastcall LoptCantCopyPropSym(tagSYM *sym)
{
    unsigned long bit = sym->field_20;
    CContext *state = &tlsContext;
    __assume(state != 0);
    return SbvTestBit(state->cantCopyProp, bit) != 0;
}
