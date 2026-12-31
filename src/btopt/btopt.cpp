// Branch tuning: a qsort comparator, arc lookup and the Pogo profile fields.
#include "tuple.h"

struct OrderItem {
    unsigned char pad[0x10];
    int order;
};

// @ 0x101c2f80 exact
int __cdecl orderComp(const void *pa, const void *pb)
{
    const OrderItem *a = (const OrderItem *)pa;
    const OrderItem *b = (const OrderItem *)pb;
    return b->order - a->order;
}

struct tagARC {
    tagARC *field_0;
    unsigned char pad_c[0xc - 4];
    tagARC *field_c;
    unsigned char pad_b8[0xb8 - 0x10];
    int field_b8;
};
struct ArcHolder {
    unsigned char pad[0xc];
    tagARC *field_c;
};
struct ArcList {
    unsigned char pad[0x1adc];
    ArcHolder *field_1adc;
};

class btopt {
    unsigned char pad_1c[0x1c];
    void *field_1c;
    unsigned char pad_1adc[0x1adc - 0x20];
    ArcHolder *field_1adc;
    unsigned char pad_2d80[0x2d80 - 0x1ae0];
    unsigned long f_2d80, f_2d84, f_2d88, f_2d8c;
    unsigned long f_2d90, f_2d94, f_2d98, f_2d9c;
    void *field_2da0;

    tagARC *getArcMatchingFirstIdx(unsigned long, unsigned long);
    void initPogoInfo(int);
    void setPogoInfo(Tuple *, __int64, __int64, int);
};

// @ 0x101c2ed0 forced reg t141 eax; reg t140 ecx; reg t145 edx
tagARC *btopt::getArcMatchingFirstIdx(unsigned long first, unsigned long second)
{
    tagARC *p = field_1adc->field_c;
    int lhs = p->field_c->field_b8;
    int rhs = p->field_0->field_c->field_b8;
    int less = lhs < rhs;
    if (less == (first < second))
        return p;
    return p->field_0;
}

// @ 0x101c2f10 exact
void btopt::initPogoInfo(int which)
{
    if (which == 0) {
        f_2d90 = f_2d80;
        f_2d94 = f_2d84;
        f_2d98 = f_2d88;
        f_2d9c = f_2d8c;
    } else {
        f_2d90 = f_2d88;
        f_2d94 = f_2d8c;
        f_2d98 = f_2d80;
        f_2d9c = f_2d84;
    }
}

struct Holder2 {
    unsigned char pad[0x18];
    Tuple *field_18;
};
struct Holder {
    Holder *field_0;
    unsigned char pad_20[0x20 - 4];
    Holder2 *field_20;
};
struct PogoInfo {
    unsigned char pad[0x20];
    __int64 first;
    __int64 second;
};
void __fastcall PogoDuplicateBranch(Tuple *, Tuple *, int);

// @ 0x101c2fa0 forced frame align pad
// frame: the original saves ecx (this) and esi at entry; cl 17 saves esi after the loop and not ecx.
void btopt::setPogoInfo(Tuple *t, __int64 a, __int64 b, int flag)
{
    Holder *h = (Holder *)field_2da0;
    Tuple *g;
    for (;;) {
        g = h->field_20->field_18;
        if (h == field_1c)
            h = 0;
        else
            h = h->field_0;
        field_2da0 = h;
        if (g->opcode == 0x546)
            break;
    }
    PogoDuplicateBranch(g, t, 0);
    PogoInfo *info = (PogoInfo *)t->field_28;
    if (flag) {
        info->first = b;
        info->second = a;
    } else {
        info->first = a;
        info->second = b;
    }
}
