// build: ltcg /Oy-
// Test whether two points-at sets might alias, including stack overlays.
#include "accessors.h"
#include "context.h"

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

// The sets from tlsContext.tls_ec48 on are fields of a lower one.
static __forceinline unsigned FieldOf(unsigned pas)
{
    _ReadWriteBarrier();                    // the count is read again
    return pas - tlsContext.tls_ec48;
}

static __forceinline unsigned BaseSet(unsigned pas)
{
    if (pas >= tlsContext.tls_ec48)
        pas = ((Field *&)tlsContext.pasMap)[FieldOf(pas)].base;
    return pas;
}

static __forceinline bool IsSpecial(unsigned pas)
{
    return ((unsigned char *&)tlsContext.firstTable)[BaseSet(pas)] == 1;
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
    if (a >= tlsContext.tls_ec48) {
        a = FieldOf(a);
        _ReadWriteBarrier();                // here and below: thread state is read again
        if (b >= tlsContext.tls_ec48 && tlsContext.compareFields) {
            unsigned other = FieldOf(b);
            unsigned *left = &((Field *&)tlsContext.pasMap)[a].object;       // both addresses before the first load
            unsigned *right = &((Field *&)tlsContext.pasMap)[other].object;
            if (*left == *right) {
                Field *fields = ((Field *&)tlsContext.pasMap);
                return fields[a].size + fields[a].offset > fields[other].offset
                    && fields[other].size + fields[other].offset > fields[a].offset;
            }
        }
        a = ((Field *&)tlsContext.pasMap)[a].base;
    }
    _ReadWriteBarrier();
    b = BaseSet(b);
    _ReadWriteBarrier();
    tagBV *right = tlsContext.pasSets[b];
    int any = CommonBits(tlsContext.pasSets[a], right);
    if (any) {
        if (IsSpecial(a) && ItfIndirPasIsPtr(b))
            return 0;
        _ReadWriteBarrier();
        if (IsSpecial(b) && ItfIndirPasIsPtr(a))
            return 0;
        return 1;
    }
    if (!tlsContext.stacked)
        return 0;
    tagPAS *p = tlsContext.pasLists[a];
    tagPAS *saved = 0;
    while (p) {
        tagSYM *sym = Read_sym(p);
        if (sym->kind == 12 && sym != tlsContext.tls_ec30 && sym != tlsContext.tls_ec34) {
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
