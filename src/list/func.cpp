// Per-function listing setup.
#include "fleet/list_s050.h"
#include "context.h"

// @ 0x1011d7b0 exact
void LiMdFuncInit(tagFUNC *)
{
    if (!tlsContext.managed)
        tlsContext.tls_98a4 = (tagListFuncTable *)&LiMdNativeFuncTable;
    else
        tlsContext.tls_98a4 = (tagListFuncTable *)&LiMdWvmFuncTable;
}
