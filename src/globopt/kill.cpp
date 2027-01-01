// Remove an expression symbol from the current sets.
#include "symbol.h"
#include "context.h"
struct tagBV;

void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x1019d440 forced frame align pad
void __fastcall GoptKillExprSym(tagSYM *sym)
{
    unsigned long bit = sym->number;
    SbvClrBit(tlsContext.available, bit);
    if (tlsContext.killed)
        SbvSetBit(tlsContext.killed, bit);
}
