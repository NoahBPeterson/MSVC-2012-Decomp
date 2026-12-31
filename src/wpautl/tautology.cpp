// Replace a comparison's operands with constants so that it is always true or false.
#include "tuple.h"


extern TupleType g_103f9880;

// @ 0x101ed3a0 exact
void __fastcall WpaMakeCmpTautology(Tuple *t, unsigned char which)
{
    Tuple *one = Tuple::MakeIntConst(g_103f9880, 1);
    Tuple *zero = Tuple::MakeIntConst(g_103f9880, 0);
    if (which == 1) {
        Tuple::ReplaceSrc(t, t->src, one);
        Tuple::ReplaceSrc(t, t->src->next, one);
    } else if (which == 2 || which == 4 || which == 6) {
        Tuple::ReplaceSrc(t, t->src, one);
        Tuple::ReplaceSrc(t, t->src->next, zero);
    } else {
        Tuple::ReplaceSrc(t, t->src, zero);
        Tuple::ReplaceSrc(t, t->src->next, one);
    }
}
