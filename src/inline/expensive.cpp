// Whether an expression is too expensive to inline.
#include "tuple.h"

// @ 0x100b98b0 forced 0,2,7,3,4,6,1,8,5~
int __fastcall ExpressionIsTooExpensive(Tuple *t)
{
    Tuple *v = (Tuple *)t->field_24;
    Tuple *p = v->prev;
    if (p->kind == 0xe)
        return 1;
    for (Tuple *iter = p->src; iter; iter = iter->next) {
        if (((1 << iter->kind) & 6) != 0) {
            Tuple *inner = (Tuple *)iter->field_24;
            if (inner->prev && ExpressionIsTooExpensive(iter))
                return 1;
        }
    }
    return 0;
}
