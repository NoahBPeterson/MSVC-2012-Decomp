// Small helpers of the global optimiser: list pool set-up, condition codes, whether a tuple can be CSEd.
#include "tuple.h"
#include "context.h"


enum tagMEMPOOL { POOL_GOPTLIST = 6 };
void freemem(tagMEMPOOL pool);

// @ 0x101ac530 exact
unsigned char GoptSetInstrBlock(Tuple *t, int *)
{
    t->field_2c = ((int &)tlsContext.instrBlock);
    return 0;
}

// @ 0x101aa750 exact
unsigned char GoptGetCondCode(Tuple *t)
{
    Tuple *def;
    Tuple *use = Tuple::FindUse(t, &def);
    if (use->kind != 0x10)
        return use->cc;
    return use->align;
}

// @ 0x1009c210 exact
void GoptListInit()
{
    freemem(POOL_GOPTLIST);
    tlsContext.freeNodes = 0;
}

// @ 0x1009c230 exact
void GoptListTerm()
{
    freemem(POOL_GOPTLIST);
    ((int &)tlsContext.freeNodes) = -1;
}

// @ 0x10155b20 forced 0,2,3,1
int GoptCantCse(Tuple *t)
{
    if (Tuple::QuerySideEffectHelper(t, 1))
        return 1;
    else
        return t->dst->next != 0;
}
