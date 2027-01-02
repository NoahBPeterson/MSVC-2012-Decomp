#include "decls.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10089e70 forced 0,2,1,3,5,14,6,7,8,9,13,10,12,15,16,11,4; shrinkwrap off; reg wanted edi; reg s esi
int __fastcall LurPostIncremented(Tuple *a, Tuple *b, Tuple *c, Tuple *d, tagLOOP *loop)
{
    Tuple *p = b->prev;
    for (;;) {
        unsigned char kind = p->kind;
        _ReadWriteBarrier(); // Keep the byte load separate from the comparison.
        if (kind == 0x19)
            break;
        p = p->prev;
    }
    if ((void *)p->reg != (void *)loop->latch)
        return 0;
    Tuple *wanted = a->dst;
    Tuple *q = b;
    while ((q = q->next) != c && q != d && q->kind != 0x19) {
        if (q->flags & 1) {
            for (Tuple *s = q->src; s; s = s->next)
                if (s->kind == 2 && s->sym->field_c_int == wanted->sym->field_c_int)
                    return 0;
        }
    }
    return 1;
}
