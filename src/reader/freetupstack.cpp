// Frees a reader tuple stack's pending list and returns the stack to the free list.
class Tuple {
public:
    int pad_00;
    Tuple *next; // 0x04

    static void __fastcall FreeList(Tuple *list);
};

struct tagTUPSTACK {
    tagTUPSTACK *next; // 0x00
    Tuple *head;       // 0x04
    Tuple *tail;       // 0x08
    int pad_0c;        // 0x0c
    Tuple *list;       // 0x10
};

extern __declspec(thread) tagTUPSTACK *tls_108e8;

// @ 0x10113510 forced 0,2/1
void __fastcall RdrFreeTupStack(tagTUPSTACK *stack)
{
    if (stack->list)
        Tuple::FreeList(stack->list);
    stack->head->next = 0;
    stack->tail = stack->head;
    stack->next = tls_108e8;
    tls_108e8 = stack;
}
