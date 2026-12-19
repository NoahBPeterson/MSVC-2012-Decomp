// Hoists the contents of a reader tuple stack into a newly appended child stack.
class Tuple {
public:
    int pad_00;
    Tuple *next; // 0x04

    static void __fastcall InsertListAfter(Tuple *dst, Tuple *first, Tuple *last);
};

struct tagTUPSTACK {
    tagTUPSTACK *next;   // 0x00
    Tuple *head;         // 0x04
    Tuple *tail;         // 0x08
    char pad_0c[0x08];
    tagTUPSTACK *parent; // 0x14
};

tagTUPSTACK *__fastcall RdrNewTupStack();

// @ 0x10177bd0 open 85% regalloc: whole body; compiler caches zero in ebx (push/pop ebx) instead of immediate 0 with a dead push/pop ecx frame slot
void __fastcall RdrHoistTupStack(tagTUPSTACK *stack)
{
    tagTUPSTACK **pp = &stack->parent;
    while (*pp)
        pp = &(*pp)->next;
    *pp = RdrNewTupStack();
    Tuple::InsertListAfter((*pp)->head, stack->head->next, 0);
    (*pp)->tail = stack->tail;
    stack->head->next = 0;
    stack->tail = stack->head;
}
