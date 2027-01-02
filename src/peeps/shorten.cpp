// Can a test instruction be shortened?
#include "tuple.h"

extern int __fastcall SzoHiZeros(Tuple *);
extern unsigned char __fastcall CCPTupCondcode(Tuple *);

// @ 0x10253730 exact
int __fastcall PpCanShortenTest(Tuple *t, unsigned n)
{
    unsigned v = (unsigned short)t->type.bits & 0xfff;
    if (v == n)
        return 1;
    unsigned diff = v - n;
    Tuple *p = t->src->next;
    if (p->kind != 7)
        return 0;
    int zeros = SzoHiZeros(p);
    if (zeros < (int)(diff * 8))
        return 0;
    Tuple *unused;
    unsigned char cc = CCPTupCondcode(Tuple::FindUse(t, &unused));
    if (cc == 1 || cc == 2 || zeros >= (int)(diff * 8) + 1)
        return 1;
    return 0;
}
