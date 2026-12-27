// build: /Oi
#include "tuple.h"
#include <string.h>
#include "context.h"
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int flags;
    Tuple *list;
    tagTUPSTACK *prelist, *postlist;
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
char *getmem(unsigned, unsigned);

// @ 0x1008ca20 forced 0,1,2,3,4,5,9,6/7,10,8; reg tail eax; reg after ecx; reg next edx; counts entry=1000 bi@17.0=0:0:0 bi@21.0=0:0:0 fill; speed off
void RdrTupStackPush(tagTUPSTACK **stack, Tuple *list)
{
    tagTUPSTACK *s;
    if (tlsContext.freeStacks) {
        _ReadWriteBarrier(); // As in RdrNewTupStack, test the free list before loading it.
        s = tlsContext.freeStacks;
        tlsContext.freeStacks = s->next;
        Tuple *head = s->head;
        memset(s, 0, sizeof(*s));
        s->head = s->tail = head;
    } else {
        s = (tagTUPSTACK *)getmem(8, sizeof(tagTUPSTACK));
        s->head = s->tail = Tuple::MakeBlock();
    }
    Tuple *tail = s->tail;
    Tuple *after = tail->next;
    tail->next = list;
    list->prev = tail;
    if (after) {
        Tuple *p = list;
        for (;;) {
            _ReadWriteBarrier(); // Keep one next-link load at the loop header.
            Tuple *next = p->next;
            if (!next)
                break;
            p = next;
        }
        p->next = after;
        after->prev = p;
    }
    for (;;) {
        _ReadWriteBarrier();
        Tuple *following = list->next;
        if (!following)
            break;
        list = following;
    }
    s->tail = list;
    s->next = *stack;
    *stack = s;
}
