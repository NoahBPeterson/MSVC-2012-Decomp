// The original reads Tuple::kind once before the loop; a non-volatile byte lets the comparison stay in memory.
#include "tuple.h"

int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x100dcf10 forced 0,9,10,1,6,7,8,12,13,2,3,4,5,11
int __fastcall PpDstUse(Tuple *a, Tuple *b)
{
    Tuple *d = b->dst;
    int is6 = a->kind == 6;
    while (d) {
        if (is6) {
            if (a->src && ItfPartialInterf(a->src, d))
                return 1;
            if (a->dst && ItfPartialInterf(a->dst, d))
                return 1;
        } else if (ItfPartialInterf(d, a)) {
            return 1;
        }
        d = d->next;
    }
    return 0;
}
