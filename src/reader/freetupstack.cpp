// Frees a reader tuple stack's pending list and returns the stack to the free list.
#include "tupstack.h"
#include "tuple.h"
#include "context.h"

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
