// Dead-store elimination driver.
// build: ltcg
#include "context.h"
struct tagFUNC;
struct tagTUPLIST;
tagTUPLIST *__fastcall PpSsaStCollectCandidates(tagFUNC *);
int __fastcall PpSsaStKillDead(tagFUNC *, tagTUPLIST *);

// @ 0x1007cec0 forced 0,1,2,4,3~
void __fastcall PpSsaDeadStores(tagFUNC *func)
{
    if (tlsContext.blockCount >= 0x7d0)
        return;
    tlsContext.tls_11cc8 = 0;
    tagTUPLIST *list;
    do {
        list = PpSsaStCollectCandidates(func);
        if (!list)
            return;
    } while (PpSsaStKillDead(func, list));
}
