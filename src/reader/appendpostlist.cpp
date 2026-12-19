// Generates and appends all queued post-list tuple stacks to a parent stack's tail.
class Tuple;

struct tagTUPSTACK {
    tagTUPSTACK *next;     // 0x00
    int pad_04;
    Tuple *tail;           // 0x08
    char pad_0c[0x0c];
    tagTUPSTACK *postList; // 0x18
};

Tuple *__fastcall RdrTupStackGen(tagTUPSTACK *stack, Tuple *tail);
void __fastcall RdrFreeTupStack(tagTUPSTACK *stack);

// @ 0x1016cb50 open 96% frame: whole body; every instruction matches except push esi/pop esi shrink-wrapped around the loop instead of in the prologue
void __fastcall RdrAppendPostList(tagTUPSTACK *stack)
{
    tagTUPSTACK *cur = stack->postList;
    Tuple *tail = stack->tail;
    while (cur) {
        tagTUPSTACK *next = cur->next;
        tail = RdrTupStackGen(cur, tail);
        RdrFreeTupStack(cur);
        cur = next;
    }
    stack->postList = 0;
    stack->tail = tail;
}
