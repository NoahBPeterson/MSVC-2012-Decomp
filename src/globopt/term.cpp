// Tear down the global optimiser's pools and thread state at the end of a function.
#include "context.h"
struct tagFUNC;

enum tagMEMPOOL { POOL_GOPTLIST = 6 };
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall HshTerm(tagFUNC *f);

// @ 0x1009b6a0 exact
void __fastcall GoptTermFunc(tagFUNC *f)
{
    freemem((tagMEMPOOL)12);
    freemem((tagMEMPOOL)9);
    freemem(POOL_GOPTLIST);
    ((volatile int &)tlsContext.haveDead) = 0, ((volatile int &)tlsContext.tls_dd3c) = 0, ((volatile int &)tlsContext.tls_dd40) = 1, ((volatile int &)tlsContext.tls_de7c) = 0;
    HshTerm(f);
}
