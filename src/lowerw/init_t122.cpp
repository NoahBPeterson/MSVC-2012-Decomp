// Lowering initialisation in lowerw.obj.
#include "fleet/lowerw_s007.h"
#include "context.h"

void __fastcall LoInitWarnBVs();

// @ 0x101b01f0 forced frame align pad
void __fastcall WvmLoInit(tagFUNC *func)
{
    (void)func;
    tlsContext.tls_1243c = 0;
    LoInitWarnBVs();
}
