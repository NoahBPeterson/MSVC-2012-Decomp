// build: ltcg /Oy-
// Test whether two points-at sets might alias, including stack overlays.
#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

CHECKED_READ(sym)

struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;
    char pad_a[0x2e];
    tagPAS *members;
};
struct tagBV {
    unsigned __int64 *bits;
    unsigned pool : 8;
    unsigned bitCount : 24;
};
struct Field {
    unsigned base, object;
    int size, offset;
};
struct ThreadState {
    char pad_0[0xebdc];
    int stacked;
    char pad_ebe0[0x10];
    tagPAS **lists;
    tagBV **sets;
    char pad_ebf8[0x14];
    unsigned char *types;
    char pad_ec10[0xc];
    Field *fields;
    char pad_ec20[0x10];
    tagSYM *globals, *safeGlobals;
    char pad_ec38[0x10];
    unsigned count;
    char pad_ec4c[0x30];
    unsigned char compareFields;
};
__declspec(thread) ThreadState tls_0;
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *);
int __fastcall ItfIsMemberOfPas(tagSYM *, unsigned);
unsigned char __fastcall ItfIndirPasIsPtr(unsigned);

static __forceinline unsigned char CommonBits(tagBV *left, tagBV *right)
{
    unsigned __int64 *y = right->bits;
    unsigned words = (left->bitCount + 63) >> 6;
    unsigned __int64 *x = left->bits;
    for (unsigned i = 0; i < words; ++i) {
        unsigned __int64 leftWord = x[i];
        unsigned __int64 rightWord = y[i];
        if (leftWord & rightWord)
            return 1;
    }
    return 0;
}

// The sets from tls_0.count on are fields of a lower one.
static __forceinline unsigned FieldOf(unsigned pas)
{
    _ReadWriteBarrier();                    // the count is read again
    return pas - tls_0.count;
}

static __forceinline unsigned BaseSet(unsigned pas)
{
    if (pas >= tls_0.count)
        pas = tls_0.fields[FieldOf(pas)].base;
    return pas;
}

static __forceinline bool IsSpecial(unsigned pas)
{
    return tls_0.types[BaseSet(pas)] == 1;
}

// @ 0x100de4f0 forced 0,1,2,3,4,5,6,7,8,10,11,12,28,29,13,14,15,17,18,20,21,22,23,30,31,9,24,25,26,27,33,34,35,36,37,39,48,53,49,50,51,52~,40,41,42,43,44,45,57,58,59,32,60,61,62,63,38,54,55,56,46,47,64/16,19; lines docs/forced/100de4f0.txt
int __fastcall ItfPasInterf(unsigned a, unsigned b)
{
    if (a == 2 || b == 2)
        return 0;
    if (a == 3 && b == 3)
        return 1;
    if (a == 3 || b == 3)
        return 0;
    if (a == b || a == 1 || b == 1)
        return 1;
    if (a >= tls_0.count) {
        a = FieldOf(a);
        _ReadWriteBarrier();                // here and below: thread state is read again
        if (b >= tls_0.count && tls_0.compareFields) {
            unsigned other = FieldOf(b);
            unsigned *left = &tls_0.fields[a].object;       // both addresses before the first load
            unsigned *right = &tls_0.fields[other].object;
            if (*left == *right) {
                Field *fields = tls_0.fields;
                return fields[a].size + fields[a].offset > fields[other].offset
                    && fields[other].size + fields[other].offset > fields[a].offset;
            }
        }
        a = tls_0.fields[a].base;
    }
    _ReadWriteBarrier();
    b = BaseSet(b);
    _ReadWriteBarrier();
    tagBV *right = tls_0.sets[b];
    int any = CommonBits(tls_0.sets[a], right);
    if (any) {
        if (IsSpecial(a) && ItfIndirPasIsPtr(b))
            return 0;
        _ReadWriteBarrier();
        if (IsSpecial(b) && ItfIndirPasIsPtr(a))
            return 0;
        return 1;
    }
    if (!tls_0.stacked)
        return 0;
    tagPAS *p = tls_0.lists[a];
    tagPAS *saved = 0;
    while (p) {
        tagSYM *sym = Read_sym(p);
        if (sym->kind == 12 && sym != tls_0.globals && sym != tls_0.safeGlobals) {
            saved = p;
            p = sym->members;
            if (!p) {
                p = saved->next;
                continue;
            }
            sym = Read_sym(p);
        }
        if (sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6) {
            for (tagSYMLIST *s = StkGetOverlayedSyms(sym); s; s = s->next)
                if ((Read_sym(s)->flags & 2) && ItfIsMemberOfPas(Read_sym(s), b))
                    return 1;
        }
        p = p->next;
        if (!p && saved) {
            p = saved->next;
            saved = 0;
        }
    }
    return 0;
}
