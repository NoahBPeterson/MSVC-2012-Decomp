// Folding a comparison of two tuples.
// @ 0x101af1d0 open 62%
#include "tuple.h"

struct tagSYM {
    unsigned bits;              // 0x00
    void *field_4;              // 0x04
    unsigned short field_8;     // 0x08
    unsigned char field_a;      // 0x0a
    unsigned char field_b;      // 0x0b
    void *field_c;              // 0x0c
    void *field_10;             // 0x10
    void *field_14;             // 0x14
    void *field_18;             // 0x18
    void *field_1c;             // 0x1c
    unsigned field_20;          // 0x20
    void *field_24;             // 0x24
    int field_28;               // 0x28
    void *field_2c;             // 0x2c
    void *field_30;             // 0x30
    void *field_34;             // 0x34
    void *field_38;             // 0x38
    void *field_3c;             // 0x3c
    unsigned char field_40[0x15]; // 0x40
    void *field_55;             // 0x55
    unsigned char field_59[7];  // 0x59
    void *field_60;             // 0x60
};

Tuple *__fastcall FindUse(Tuple *t, Tuple *out);
__int64 __cdecl alldvrm(__int64 b, __int64 c);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
void __cdecl Init(Tuple *t, unsigned x, unsigned y);
void *__fastcall GoptListAddUnique(void *list, void *item);

static __int64 mk64(int lo, int hi)
{
    return (__int64)(unsigned)lo | ((__int64)(unsigned)hi << 32);
}

static __int64 adjust(__int64 q, unsigned char tag)
{
    unsigned esi = (unsigned)q;
    unsigned edi = (unsigned)((unsigned __int64)q >> 32);
    if (tag == 3 || tag > 5) {
        if ((int)edi < 0)
            return q;
        if ((int)edi > 0)
            esi++;
        else if (esi != 0)
            esi++;
    } else {
        if ((int)edi > 0)
            return q;
        if ((int)edi < 0) {
            esi--;
            edi--;
        } else if ((int)esi < 0) {
            esi--;
            edi--;
        }
    }
    return (__int64)((unsigned __int64)edi << 32 | esi);
}

void __fastcall LoptCompareFold(Tuple *a, Tuple *b, Tuple *c, unsigned long d, Tuple *e)
{
    __int64 bv, cv;
    if (b->kind == 7) {
        unsigned *bp = (unsigned *)&bv;
        unsigned *cp = (unsigned *)&cv;
        bp[0] = b->field_28;
        bp[1] = b->field_2c;
        cp[0] = c->field_28;
        cp[1] = c->field_2c;
    } else {
        bv = (__int64)b->sym->field_28;
        cv = (__int64)c->sym->field_28;
    }
    Tuple *found = FindUse(a, (Tuple *)0);
    unsigned char tag;
    if (found->kind == 0x11)
        tag = (unsigned char)(found->condition & 0x1f);
    else
        tag = (unsigned char)found->field_3c;
    d -= 0x52c;
    *(unsigned char *)((char *)&c + 3) = tag;
    __int64 q;
    if (d == 0) {
        q = bv - cv;
    } else {
        q = alldvrm(bv, cv);
        if (q != 0)
            q = adjust(q, tag);
    }
    Tuple *t = a->src;
    Tuple *u = t->next;
    Tuple *ic = MakeIntConst(u->type, (__int64)(int)u->type.bits);
    ReplaceSrc(a, u, ic);
    ReplaceSrc(a, t, e);
    a->type.bits = (unsigned)c;
    e->sym->field_60 = GoptListAddUnique(e->sym->field_60, a);
}
