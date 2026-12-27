// Lowering: clearing the warning bit vectors.
#include "context.h"
struct tagBV;

void __fastcall SbvFree(tagBV *bv);

// @ 0x101ae360 exact
void __fastcall LoClearWarnBVs()
{
    SbvFree(tlsContext.divisionLines);
    SbvFree(tlsContext.remainderLines);
}
