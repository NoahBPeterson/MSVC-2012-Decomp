// Region-constant tests over a tuple tree.
#include "tuple.h"

unsigned char __fastcall LoptIsRegionConstant(Tuple *t);

// @ 0x101595a0 forced 0,2,3,4,5,7,6,1,8,9
unsigned char __fastcall LoptIsTreeRegionConstant(Tuple *t)
{
    if (LoptIsRegionConstant(t))
        return 1;
    if (!((1u << t->kind) & 6))
        return 0;
    Tuple *q = t->first->prev;
    if (!q)
        return 0;
    Tuple *s = q->src;
    if (!s)
        return 0;
    for (;;) {
        if (!LoptIsTreeRegionConstant(s))
            return 0;
        s = s->next;
        if (!s)
            return 1;
    }
}
