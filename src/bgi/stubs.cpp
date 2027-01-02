// Stubs, TLS helpers and small predicates from bgi.obj.
#include "fleet/bgi_s028.h"
#include "context.h"

// @ 0x101c8d80 exact
void SetStackAlignment(tagFUNC *func)
{
    StkSetStackAlignment(func);
    tlsContext.tls_b97c = func->alignment;
}

// @ 0x101c8be0 exact
void RemoveArgTuple(Tuple *t)
{
    Tuple::UnlinkDst(t, t->dst);
    Tuple::UnlinkSrc(t, t->src);
    t->opcode = MapOpcode(0x4f6);
}
