// build: ltcg
// Assign an existing or recycled points-at slot to a temporary. The whole-program link knows that ItfIsMemberOfPas
// writes nothing, so what the walk reads before it stays valid after it; its body is below.
#include "accessors.h"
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
struct ThreadState {                // starts at 0x50 of the thread's block
    char pad_50[0xdcf4 - 0x50];
    int enabled;
    char pad_dcf8[0xebf0 - 0xdcf8];
    tagPAS **sets;
    tagBV **bits;
    char pad_ebf8[0x24];
    Extended *extended;
    char pad_ec20[0x10];
    tagSYM *first;
    tagSYM *second;
    char pad_ec38[0x10];
    unsigned limit;
    char pad_ec4c[4];
    unsigned count;
    char pad_ec54[0xc];
    unsigned lower;
    char pad_ec64[0x40];
    unsigned firstSet;
    unsigned firstBit;
    unsigned nextSet;
    unsigned nextBit;
};
extern __declspec(thread) ThreadState tls_50;

// The address of the thread block is taken, so a call may change what is in it.
static __forceinline ThreadState *State()
{
    return &tls_50;
}
CHECKED_READ(sets)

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
    if (index >= tls_50.limit)
        index = tls_50.extended[index - tls_50.limit].index;
    switch (s->kind) {
    case 4:
    case 5:
        if (!(s->flags & 2))
            return 0;
        if (s->flags & 4) {
            for (tagPAS *p = tls_50.sets[index]; p; p = p->next) {
                if (p->sym->kind == 12) {
                    for (tagPAS *m = p->sym->members; m; m = m->next)
                        if (m->sym == s)
                            return 1;
                } else if (p->sym == s) {
                    return 1;
                }
            }
        } else if (index >= tls_50.lower) {
            for (tagPAS *p = tls_50.sets[index]; p; p = p->next)
                if (p->sym == s)
                    return 1;
        }
        break;
    case 7:
    case 8:
        if ((s->flags & 4) && !(s->flags & 2))
            return 0;
        if (!s->symbol || (s->symbol->flags & 0x2000)) {
            for (tagPAS *p = tls_50.sets[index]; p; p = p->next)
                if (p->sym == s || p->sym == tls_50.first)
                    return 1;
        } else {
            for (tagPAS *p = tls_50.sets[index]; p; p = p->next)
                if (p->sym == s || p->sym == tls_50.second)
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
    if (tls_50.enabled && !FWvmSafe.value) {
        for (unsigned set = tls_50.firstSet; set < tls_50.limit; ++set) {
            if (ItfIsMemberOfPas(base, set)) {
                SSSetPASIndex(symbol, set);
                return;
            }
        }
        if (tls_50.nextSet >= tls_50.limit) {
            tls_50.nextSet = tls_50.firstSet;
            tls_50.nextBit = tls_50.firstBit;
        }
        unsigned pas = tls_50.nextSet++;
        unsigned bit = tls_50.nextBit++;
        tls_50.sets[pas] = AddToPas(Read_sets(State())[pas], base, 0);
        if (!tls_50.bits[pas])
            tls_50.bits[pas] = FbvCreate(Pool1, tls_50.count);
        FbvSetBit(tls_50.bits[pas], bit);
        SSSetPASIndex(symbol, pas);
    } else {
        SSSetPASIndex(symbol, 1);
    }
}
