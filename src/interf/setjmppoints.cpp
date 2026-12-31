// Populate points-at lists and dense bit vectors for the setjmp sites
// and for each function interference entry.
#include "symbol.h"
#include "context.h"
enum tagMEMPOOL { DefaultPool, SetPool };
struct tagBV;
struct AliasInfo {
    char pad_0[0x10];
    void *next;
};
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSETJMPLIST {
    tagSETJMPLIST *next;
    tagBV *snapshot;
    class Tuple *site;
    tagPAS *symbols;
    unsigned index;
};
struct tagFUNCINTERF {
    tagFUNCINTERF *next;
    char pad_4[8];
    tagPAS *symbols;
    unsigned index;
};
tagBV *__fastcall FbvCreate(tagMEMPOOL, unsigned long);
void __fastcall FbvOr(tagBV *, tagBV *);
void __fastcall FbvSetBit(tagBV *, unsigned long);
void __fastcall SymSetAddrTaken(tagSYM *);
tagPAS *__fastcall AddToPas(tagPAS *, tagSYM *, int);

// @ 0x101aeb40 forced 0,1,2,3,4,8,9,10,11,13,14,15,16,17,18,19,20,21,22,23,24,25,5,7,6/12
void __fastcall AddSetjmpPointsAtSets(tagSETJMPLIST *sites, tagFUNCINTERF *funcs, unsigned bits)
{
    for (; sites; sites = sites->next) {
        tagBV *v = FbvCreate(SetPool, bits);
        tlsContext.pasSets[sites->index] = v;
        for (tagPAS *p = sites->symbols; p; p = p->next) {
            FbvSetBit(v, p->sym->bit_3c);
            tagSYM *s = p->sym;
            if (!(s->flags & 2)) {
                if (s->info_c->next)
                    SymSetAddrTaken(s);
                else
                    s->flags |= 2;
            }
        }
        if (tlsContext.tls_ec30->targets)
            FbvOr(v, tlsContext.tls_ec30->targets);
        else
            FbvSetBit(v, 0);
        if (tlsContext.tls_ec34->targets)
            FbvOr(v, tlsContext.tls_ec34->targets);
        sites->symbols = AddToPas(sites->symbols, tlsContext.tls_ec30, 0);
        if (tlsContext.tls_ec34->members_p)
            sites->symbols = AddToPas(sites->symbols, tlsContext.tls_ec34, 0);
        tlsContext.pasLists[sites->index] = sites->symbols;
    }
    for (; funcs; funcs = funcs->next) {
        tlsContext.pasLists[funcs->index] = funcs->symbols;
        tagBV *v = FbvCreate(SetPool, bits);
        tlsContext.pasSets[funcs->index] = v;
        for (tagPAS *p = funcs->symbols; p; p = p->next)
            FbvSetBit(v, p->sym->bit_3c);
    }
}
