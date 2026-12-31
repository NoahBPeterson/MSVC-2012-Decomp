// The loop optimiser's scratch list: clear it, and free it for good.
#include "tuple.h"
#include "context.h"

void LoptScratchClear();

void LoptCalcClear();

// @ 0x1015bb70 exact
void LoptScratchTerm()
{
    LoptScratchClear();
    Tuple::Free(tlsContext.tls_ddec);
    Tuple::Free(tlsContext.tls_ddf0);
    tlsContext.tls_ddec = 0;
    tlsContext.tls_ddf0 = 0;
}
