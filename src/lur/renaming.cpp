#include "lur.h"
#include "context.h"

// @ 0x1016ff60 exact
void __fastcall LurRenameResetReductionRenaming()
{
    tlsContext.renamedCount = 0;
    int *dst = tlsContext.tls_f05c;
    for (int i = 0; i < 0x20; ++i)
        dst[i] = 0;
}
