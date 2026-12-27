// Runs the linear-scan register allocator driver for a function.
#include "context.h"
struct tagFUNC;
enum tagMEMPOOL { MEMPOOL_LSRA = 8 };

void __fastcall LsraInitialize(tagFUNC *fn);
void __fastcall LsraBuildLocalIntervals(tagFUNC *fn);
void __fastcall LsraBuildGlobalIntervals(tagFUNC *fn);
void __fastcall LsraProcessIntervals(tagFUNC *fn);
void __fastcall LsraAssignRegsAndSpills(tagFUNC *fn);
void __fastcall freemem(tagMEMPOOL pool);

// @ 0x10091160 forced 0,2,1; conv ?LsraProcessIntervals@@YIXPAUtagFUNC@@@Z dead=0; conv ?LsraAssignRegsAndSpills@@YIXPAUtagFUNC@@@Z dead=0
void __fastcall LinScanRegAlloc(tagFUNC *fn)
{
    LsraInitialize(fn);
    LsraBuildLocalIntervals(fn);
    if (tlsContext.globalCount > 0)
        LsraBuildGlobalIntervals(fn);
    LsraProcessIntervals(fn);
    LsraAssignRegsAndSpills(fn);
    freemem(MEMPOOL_LSRA);
}
