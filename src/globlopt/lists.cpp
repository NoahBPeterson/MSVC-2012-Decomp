// The loop optimiser's candidate and scratch lists, and the arguments of a call.
#include "tuple.h"
#include "context.h"

struct tagGOPTLIST;
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);

// @ 0x10160f60 exact
void LoptAddCandidate(Tuple *t)
{
    tlsContext.tls_ddc0 = GoptListPush(tlsContext.tls_ddc0, t);
}

// @ 0x10160fd0 exact
void LoptAddScratch(Tuple *t)
{
    tlsContext.tls_ddc4 = GoptListPush(tlsContext.tls_ddc4, t);
}

// @ 0x101ad850 forced 0,5,1,2,3,4
Tuple *LoptGetArg(int n, Tuple *call)
{
    Tuple *arg = call->src;
    switch (n) {
    case 1: break;
    case 2: arg = arg->next; break;
    case 3: arg = arg->next->next; break;
    case 4: arg = arg->next->next->next; break;
    default: arg = arg->next->next->next->next; break;
    }
    return ((Tuple *)arg->field_24)->prev->src;
}
