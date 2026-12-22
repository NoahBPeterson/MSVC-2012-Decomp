#include "tuple.h"
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int flags;
};
void SduRemoveTree(Tuple *);
Tuple *SduRemoveNoEffect(Tuple *, int);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101137d0 forced 0,6,10,7,2,3,4,5,8,13,9,11,12,1/14,15; frame align pad; reg where edi; reg tail ebx; spill k0; reg after ecx; reg next edx; counts entry=1000 bi@45.0=0:0:0 fill; speed off; reg t254 edx
Tuple *RdrTupStackGen(tagTUPSTACK *s, Tuple *where)
{
    if (s->flags & 0x20) {
        SduRemoveTree(s->tail);
        s->tail = Tuple::GetListTail(s->head);
    } else {
        Tuple *tail = SduRemoveNoEffect(s->tail, 0);
        if ((tail->flags & 1) && tail->opcode == 0x54e) {
            unsigned char kind = tail->prev->kind;
            unsigned leaf = (1u << kind) & 0xffe;
            __assume(leaf <= 0xffe);
            if (leaf && kind == 6) {
                _ReadWriteBarrier();
                SduRemoveNoEffect(tail->prev, 0);
            }
        }
        s->tail = tail;
    }
    Tuple *head = s->head;
    if (head->next) {
        _ReadWriteBarrier(); // Reload the first tuple when splicing the list.
        Tuple *after = where->next;
        Tuple *first = head->next;
        where->next = first;
        first->prev = where;
        if (after) {
            for (;;) {
                _ReadWriteBarrier(); // Keep one next-link load at the loop header.
                Tuple *next = first->next;
                if (!next)
                    break;
                first = next;
            }
            first->next = after;
            after->prev = first;
        }
        where = s->tail;
        s->head->next = 0;
        s->tail = s->head;
    }
    return where;
}
