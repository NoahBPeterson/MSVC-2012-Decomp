// Freeing a function's use-def chains.
#include "tuple.h"
#include "context.h"

struct tagFUNC;

enum tagMEMPOOL { POOL_LGO_DUCHAIN = 8 };
void __fastcall freemem(tagMEMPOOL pool);

struct DUChains {
    int field_0;
    int field_4;
};

// @ 0x1007ba90 exact
void __fastcall LgoFreeDUChains(tagFUNC *func)
{
    freemem(POOL_LGO_DUCHAIN);
    ((DUChains &)tlsContext.chains).field_0 = 0;
    ((DUChains &)tlsContext.chains).field_4 = 0;
}
