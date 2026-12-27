// build: /Oi
#include "tuple.h"
#include <string.h>
#include "accessors.h"
#include "context.h"

CHECKED_READ(head)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// RdrNewTupStack allocates seven words, including the two pending lists.
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int field_c;
    Tuple *list;
    tagTUPSTACK *prelist, *postlist;
};
char *getmem(unsigned, unsigned);
Tuple *RdrTupStackGen(tagTUPSTACK *, Tuple *);
void RdrFreeTupStack(tagTUPSTACK *);

// @ 0x100be320 forced 0,1,3,2; frame align pad
tagTUPSTACK *RdrNewTupStack()
{
    tagTUPSTACK *stack;
    if (tlsContext.freeStacks) {
        _ReadWriteBarrier(); // Test the free list in memory before loading its head.
        stack = tlsContext.freeStacks;
        tlsContext.freeStacks = stack->next;
        Tuple *head = stack->head;
        memset(stack, 0, sizeof(*stack));
        stack->head = stack->tail = head;
    } else {
        stack = (tagTUPSTACK *)getmem(8, sizeof(tagTUPSTACK));
        stack->head = stack->tail = Tuple::MakeBlock();
    }
    return stack;
}

// @ 0x10113740 forced 0,2,4,1/3
Tuple *RdrTupStackPop(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    Tuple *list = s->head->next;
    if (list)
        list->prev = 0;
    *stack = s->next;
    if (s->list)
        Tuple::FreeList(s->list);
    s->head->next = 0;
    s->tail = s->head;
    s->next = tlsContext.freeStacks;
    tlsContext.freeStacks = s;
    return list;
}

// @ 0x10113480 forced 0,1,2,3,4,5,6,8,9,7; frame align pad; reg t203 ecx
void RdrInsertPrelist(tagTUPSTACK *stack)
{
    Tuple *head = Tuple::MakeBlock();
    Tuple *tail = head;
    tagTUPSTACK *next;
    for (tagTUPSTACK *p = stack->prelist; p; p = next) {
        next = p->next;
        tail = RdrTupStackGen(p, tail);
        RdrFreeTupStack(p);
    }
    if (head->next) {
        if (Read_head(stack)->next)
            Tuple::InsertListAfter(tail, Read_head(stack)->next, 0);
        else
            stack->tail = tail;
        Read_head(stack)->next = head->next;
        Read_head(stack)->next->prev = 0;
    }
    stack->prelist = 0;
    Tuple::Free(head);
}

enum p1opcodes_e { Compare31 = 31, Compare32, Compare33, Compare34, Compare35 };
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);
struct ComparisonFlags {
    unsigned : 14;
    unsigned condition : 4;
};

// @ 0x10194c90 forced 0,1,2,3,7,10,11,9,4,5,8,6; reg _slots edx
void RdrCompareOps(tagTUPSTACK **stack, p1opcodes_e op)
{
    // The address passed to RdrBinaryOp is the upper word of an eight-byte frame.
    tagTUPSTACK *slots[2];
    tagTUPSTACK *&s = slots[1];
    s = *stack;
    unsigned char condition;
    switch (op) {
    case Compare31: condition = 2; break;
    case Compare32: condition = 1; break;
    case Compare33: condition = 4; break;
    case Compare34: condition = 6; break;
    case Compare35: condition = 3; break;
    default: condition = 5; break;
    }
    RdrBinaryOp(&s, 0x53d, 0);
    *stack = s;
    ((ComparisonFlags *)&s->tail->dst->operandFlags)->condition = condition;
}
