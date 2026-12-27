#include "pogopdb.h"
#include "context.h"

struct tagPGDBRANCHRECORD;
extern "C" __declspec(dllimport) tagPGDBRANCHRECORD * __stdcall PogoDbReadBranchDataEx(tagPGDBRANCHRECORD *rec, PogoDbState *db);

// @ 0x10217340 exact
int __fastcall PogoQueryMDSProbes()
{
    return ((PogoDbState *)tlsContext.tls_10814)->flags & 1;
}

// @ 0x10217360 exact
tagPGDBRANCHRECORD * __fastcall PogoReadBranchData(tagPGDBRANCHRECORD *rec)
{
    return PogoDbReadBranchDataEx(rec, ((PogoDbState *&)tlsContext.tls_10814));
}

// @ 0x10217420 exact
void __fastcall PogoSetPogoInstMemoryReservationMode(int on)
{
    if (g_103fa244.value) {
        if (on)
            g_103fa244.value->flags |= 0x08000000;
        else
            g_103fa244.value->flags &= 0xf7ffffff;
    }
}

// @ 0x10217290 exact
int __fastcall PogoQueryInlineDataSet()
{
    return (tlsContext.dataSet->flags >> 30) & 1;
}
