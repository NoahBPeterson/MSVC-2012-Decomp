// Reset the functional-unit bookkeeping before scheduling a new region.
#include "context.h"
struct FuncUnit {
    int avail;
    char rest[8];               // 0xc bytes per functional unit
};

// @ 0x100e5f30 exact
void __fastcall SchmdResetFuncUnit()
{
    for (int i = 0; i < tlsContext.unitCount; ++i)
        ((FuncUnit *)&tlsContext.functionalUnits[2])[i].avail = 0;
    tlsContext.separateIndex = 0;
}
