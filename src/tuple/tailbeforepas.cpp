#include "tuple.h"

// The last tuple of a list in front of the first volatile memory reference, or 0.
// @ 0x100bfeb0 forced 0,1,3,4,6,7,8,10,5~,2,9
Tuple *Tuple::GetListTailBeforeVolatilePas(Tuple *t)
{
    if (t && t->kind == 11 && (t->operandFlags & 0x100))
        return 0;
    for (; t; t = t->next)
        if (!t->next || (t->next->kind == 11 && (t->next->operandFlags & 0x100)))
            return t;
    return 0;
}
