// Generates and appends all queued post-list tuple stacks to a parent stack's tail.
#include "tupstack.h"
class Tuple;

Tuple *__fastcall RdrTupStackGen(tagTUPSTACK *stack, Tuple *tail);
void __fastcall RdrFreeTupStack(tagTUPSTACK *stack);

// @ 0x1016cb50 forced frame align pad
void __fastcall RdrAppendPostList(tagTUPSTACK *stack)
{
    tagTUPSTACK *cur = stack->postlist;
    Tuple *tail = stack->tail;
    while (cur) {
        tagTUPSTACK *next = cur->next;
        tail = RdrTupStackGen(cur, tail);
        RdrFreeTupStack(cur);
        cur = next;
    }
    stack->postlist = 0;
    stack->tail = tail;
}
