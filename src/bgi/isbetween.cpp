// Whether a lies on the chain of previous tuples between b and c (bgi.obj).
#include "tuple.h"

// @ 0x101c86e0 forced 0,2,3,1,4,5,6
int IsBetween(Tuple *a, Tuple *b, Tuple *c)
{
    while ((b = b->prev) != c->prev) {
        if (b == a)
            return 1;
    }
    return 0;
}
