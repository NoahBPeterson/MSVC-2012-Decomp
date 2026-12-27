// Set-up and tear-down of the global optimiser's per-function state.
#include "context.h"
struct tagFUNC;

enum tagMEMPOOL { MPOOL_12 = 0xc, MPOOL_9 = 9, MPOOL_6 = 6 };
void __fastcall freemem(tagMEMPOOL);
void __fastcall GdfInitFunc(tagFUNC *fn);

// @ 0x10187d50 forced frame align pad
void __fastcall GoptInitFunc(tagFUNC *fn)
{
    tagFUNC **home = &fn;
    freemem(MPOOL_12);
    freemem(MPOOL_9);
    freemem(MPOOL_6);
    tlsContext.haveDead = 1;
    tlsContext.tls_dd3c = 1;
    tlsContext.tls_dd40 = 0;
    GdfInitFunc(*home);
    tlsContext.rebuildGraph = 0;
    tlsContext.enableClass12 = 0;
    ((int &)tlsContext.tls_de34) = -1;
    tlsContext.tls_de61 = 1;
}
