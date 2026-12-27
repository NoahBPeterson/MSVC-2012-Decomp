// build: ltcg
// Assign an existing or recycled points-at slot to a temporary. The whole-program link knows that ItfIsMemberOfPas
// writes nothing, so what the walk reads before it stays valid after it; its body is below.
#include "accessors.h"
#include "context.h"
struct tagBV;
struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned flags;
};
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[0x28];
    tagPAS *members;
};
struct Extended {
    unsigned index;
    char pad_4[0xc];
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The address of the thread block is taken, so a call may change what is in it.
static __forceinline CContext *State()
{
    return &tlsContext;
}
CHECKED_READ(pasLists)

enum tagMEMPOOL { Pool1 = 1 };
tagPAS *__fastcall AddToPas(tagPAS *, tagSYM *, int);
tagBV *__fastcall FbvCreate(tagMEMPOOL, unsigned long);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned __fastcall SSSetPASIndex(tagSYMBOL *, unsigned);

__declspec(noinline) int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned index)
{
    if (index == 1)
        return 1;
    tagSYM *s = sym->base;
    if (index >= tlsContext.tls_ec48)
        index = ((Extended *&)tlsContext.pasMap)[index - tlsContext.tls_ec48].index;
    switch (s->kind) {
    case 4:
    case 5:
        if (!(s->flags & 2))
            return 0;
        if (s->flags & 4) {
            for (tagPAS *p = tlsContext.pasLists[index]; p; p = p->next) {
                if (p->sym->kind == 12) {
                    for (tagPAS *m = p->sym->members; m; m = m->next)
                        if (m->sym == s)
                            return 1;
                } else if (p->sym == s) {
                    return 1;
                }
            }
        } else if (index >= tlsContext.lower) {
            for (tagPAS *p = tlsContext.pasLists[index]; p; p = p->next)
                if (p->sym == s)
                    return 1;
        }
        break;
    case 7:
    case 8:
        if ((s->flags & 4) && !(s->flags & 2))
            return 0;
        if (!s->symbol || (s->symbol->flags & 0x2000)) {
            for (tagPAS *p = tlsContext.pasLists[index]; p; p = p->next)
                if (p->sym == s || p->sym == tlsContext.tls_ec30)
                    return 1;
        } else {
            for (tagPAS *p = tlsContext.pasLists[index]; p; p = p->next)
                if (p->sym == s || p->sym == tlsContext.tls_ec34)
                    return 1;
        }
        break;
    }
    return 0;
}

// @ 0x10103220 forced 0,1,2,3,4,5,7,9,10,11,6,13,12,8
void __fastcall ItfAddPasForTmpVar(tagSYM *temp)
{
    tagSYM *base = temp->base;
    tagSYMBOL *symbol = base->symbol;
    if (tlsContext.optimizing && !FWvmSafe.value) {
        for (unsigned set = tlsContext.tls_eca4; set < tlsContext.tls_ec48; ++set) {
            if (ItfIsMemberOfPas(base, set)) {
                SSSetPASIndex(symbol, set);
                return;
            }
        }
        if (tlsContext.tls_ecac >= tlsContext.tls_ec48) {
            tlsContext.tls_ecac = tlsContext.tls_eca4;
            tlsContext.tls_ecb0 = tlsContext.tls_eca8;
        }
        unsigned pas = tlsContext.tls_ecac++;
        unsigned bit = tlsContext.tls_ecb0++;
        tlsContext.pasLists[pas] = AddToPas(Read_pasLists(State())[pas], base, 0);
        if (!tlsContext.pasSets[pas])
            tlsContext.pasSets[pas] = FbvCreate(Pool1, tlsContext.symCount);
        FbvSetBit(tlsContext.pasSets[pas], bit);
        SSSetPASIndex(symbol, pas);
    } else {
        SSSetPASIndex(symbol, 1);
    }
}
