// Frees a reader tuple stack's pending list and returns the stack to the free list.
#include "tuple.h"
#include "context.h"

struct tagTUPSTACK {
    tagTUPSTACK *next; // 0x00
    Tuple *head;       // 0x04
    Tuple *tail;       // 0x08
    int pad_0c;        // 0x0c
    Tuple *list;       // 0x10
};

// @ 0x10113510 forced 0,2/1
void __fastcall RdrFreeTupStack(tagTUPSTACK *stack)
{
    if (stack->list)
        Tuple::FreeList(stack->list);
    stack->head->next = 0;
    stack->tail = stack->head;
    stack->next = tlsContext.freeStacks;
    tlsContext.freeStacks = stack;
}
