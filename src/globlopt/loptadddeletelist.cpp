// build: ltcg
// Adding a tuple to the loop optimiser's delete list, once.
#include "context.h"
class Tuple;

struct tagGOPTLIST {
    tagGOPTLIST *next;                      // 0
    Tuple *node;                            // 4
};

tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);

// Its body stands in globopt/cse.cpp. It is here because the linked caller keeps the tuple in edx over the call.
__declspec(noinline) unsigned char __fastcall GoptIsOnList(tagGOPTLIST *list, Tuple *node)
{
    for (; list; list = list->next)
        if (list->node == node)
            return 1;
    return 0;
}

// @ 0x10160be0 forced 0,2,3,1
unsigned char __fastcall LoptAddDeleteList(Tuple *t)
{
    if (GoptIsOnList(tlsContext.tls_ddc8, t))
        return 0;
    tlsContext.tls_ddc8 = GoptListPush(tlsContext.tls_ddc8, t);
    return 1;
}
