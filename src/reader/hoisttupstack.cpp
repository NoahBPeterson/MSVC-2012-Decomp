// Hoists the contents of a reader tuple stack into a newly appended child stack.
#include "tupstack.h"
#include "tuple.h"

tagTUPSTACK *__fastcall RdrNewTupStack();

// @ 0x10177bd0 forced frame align pad; reg t148 ecx
void __fastcall RdrHoistTupStack(tagTUPSTACK *stack)
{
    // `next` is the first field, so a stack is the address of its own link: the original steps
    // `last = *last` over the links and so jumps into the loop's load without a load before it.
    tagTUPSTACK **parent = &stack->prelist, **last;
    for (last = parent; *last; last = (tagTUPSTACK **)*last)
        ;
    *last = RdrNewTupStack();
    Tuple::InsertListAfter((*last)->head, stack->head->next, 0);
    (*last)->tail = stack->tail;
    stack->head->next = 0;
    stack->tail = stack->head;
}
