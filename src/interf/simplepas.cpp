// interf.obj: the simple PAS number of a symbol, following the maps kept for it.
#include "internal.h"
#include "context.h"

struct PasWord { unsigned lo, hi; };
struct tagPAS { tagPAS *next; tagSYM *sym; };

int __fastcall ItfIsAggregatePasIndex(unsigned pas);
unsigned long FbvCount(tagBV *bv);

// @ 0x10179f00 forced 0,1,2,3,4,5,6,8,9,7
tagSYM *__fastcall ItfSimplePasIndex(unsigned pas)
{
    // The remap path reads the PAS limit again for the subtraction.
    if (pas >= *(volatile unsigned *)&tlsContext.tls_ec48)
        pas = ((PasWord *&)tlsContext.pasMap)[(pas - tlsContext.tls_ec48) * 2].lo;
    if (ItfIsAggregatePasIndex(pas))
        return 0;
    tagBV *bv = tlsContext.pasSets[pas];
    if (!bv)
        return 0;
    tagPAS *entry = tlsContext.pasLists[pas];
    if (!entry || entry->next)
        return 0;
    tagSYM *leaf = entry->sym;
    if (leaf->byte_8 != 0xc)
        return FbvCount(bv) == 1 ? leaf : 0;
    return 0;
}
