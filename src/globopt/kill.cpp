// Remove an expression symbol from the current sets.
#include "context.h"
struct tagBV;
struct tagSYM { char pad_0[0x20]; unsigned field_20; };

void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x1019d440 forced frame align pad
void __fastcall GoptKillExprSym(tagSYM *sym)
{
    unsigned long bit = sym->field_20;
    SbvClrBit(tlsContext.available, bit);
    if (tlsContext.killed)
        SbvSetBit(tlsContext.killed, bit);
}
