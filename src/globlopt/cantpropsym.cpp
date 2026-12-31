// Whether a symbol may not be copied into, from the compiler's bit vector of such symbols.
#include "symbol.h"
#include "tuple.h"
#include "context.h"

struct tagBV;

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x10199ef0 exact
unsigned char __fastcall LoptCantCopyPropSym(tagSYM *sym)
{
    unsigned long bit = sym->number;
    CContext *state = &tlsContext;
    __assume(state != 0);
    return SbvTestBit(state->cantCopyProp, bit) != 0;
}
