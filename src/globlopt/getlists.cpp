// Taking the front item off the loop optimiser's candidate, scratch and delete lists.
#include "tuple.h"
#include "context.h"

struct tagGOPTLIST;
tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item);

// @ 0x1015f160 exact
Tuple *LoptGetDeleteList()
{
    Tuple *t;
    tlsContext.tls_ddc8 = GoptListPop(tlsContext.tls_ddc8, (void **)&t);
    return t;
}

// @ 0x1015f190 exact
Tuple *LoptGetScratch()
{
    Tuple *t;
    tlsContext.tls_ddc4 = GoptListPop(tlsContext.tls_ddc4, (void **)&t);
    return t;
}

// @ 0x1015f3f0 exact
Tuple *LoptGetCandidate()
{
    Tuple *t;
    tlsContext.tls_ddc0 = GoptListPop(tlsContext.tls_ddc0, (void **)&t);
    return t;
}
