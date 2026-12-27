// Resets line-number tracking state when neither flag prevents it.
#include "context.h"

// @ 0x10194ed0 exact
void __fastcall LinResetInfo()
{
    if (!tlsContext.compilingInlinee && !tlsContext.tls_6a8) {
        tlsContext.firstRange = 0;
        tlsContext.freeRanges = 0;
        tlsContext.highestVirtualLine = 0;
        tlsContext.tls_11554 = 0;
    }
    tlsContext.lastRange = 0;
    tlsContext.fileName = 0;
    tlsContext.tls_11544 = 1;
}
