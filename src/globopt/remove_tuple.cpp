// Drop a tuple from the pending-removal list, then remove it from the instruction stream.
#include "tuple.h"
#include "context.h"
struct tagGOPTLIST { tagGOPTLIST *next; Tuple *node; };
tagGOPTLIST *GoptListRemove(tagGOPTLIST *, void *);

// @ 0x10156ee0 forced 0,2/1; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; shrinkwrap off
void GoptRemove(Tuple *t)
{
    if (tlsContext.tls_de44)
        tlsContext.tls_de44 = GoptListRemove(tlsContext.tls_de44, t);
    Tuple::Remove(t, 0);
}
