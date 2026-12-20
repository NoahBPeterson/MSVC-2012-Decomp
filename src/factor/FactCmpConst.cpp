// Orders constants by magnitude, the largest first, and constants before non-constants; comparator of FactConstSort.
#include "tuple.h"

Tuple *FactGetFactor(Tuple *);

// @ 0x1016f0d0 open 80% frame: original keeps the second factor in a stack slot (ebp frame, push ebx) and loads it after the first abs; we keep all in registers and compare differently
int FactCmpConst(Tuple *a, Tuple *b)
{
    Tuple *x = FactGetFactor(a);
    Tuple *y = FactGetFactor(b);
    int r = 0;
    if (y->kind == 7) {
        if (x->kind == 7) {
            __int64 vx = *(__int64 *)&x->field_28;
            if (vx < 0)
                vx = -vx;
            __int64 vy = *(__int64 *)&y->field_28;
            if (vy < 0)
                vy = -vy;
            r = (unsigned __int64)vx > (unsigned __int64)vy ? -1 : vx != vy;
        } else
            r = 1;
    } else
        r = (x->kind != 7) - 1;
    return r;
}
