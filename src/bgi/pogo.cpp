#include "fleet/bgi_s028.h"
#include "context.h"

extern int external_unknown();
__declspec(noinline) void PogoHandleLateIntrinsicBranch(Tuple *t, int kind)
{
    int r = external_unknown();
    (void)t; (void)kind; (void)r;
}

// @ 0x101c6d50 forced frame align pad
void HandlePogo(Tuple *t)
{
    if (tlsContext.profileMode)
        PogoHandleLateIntrinsicBranch(t, 1);
}
