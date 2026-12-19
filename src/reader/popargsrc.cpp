// Pops an argument source tuple from the reader stack and frees its wrapper tuple.
struct tagTUPSTACK;

class Tuple {
public:
    int pad_00;
    Tuple *next;         // 0x04
    int opcode;          // 0x08
    char pad_0c[0x10];
    unsigned long flags; // 0x1c
    char pad_20[0x10];
    Tuple *srcs;         // 0x30

    static void __fastcall Free(Tuple *t);
};

Tuple *__fastcall RdrTupStackPop(tagTUPSTACK **stack);

// @ 0x1008c2a0 forced 0,3/1,2
Tuple *__fastcall RdrPopArgSrc(tagTUPSTACK **stack)
{
    Tuple *t = RdrTupStackPop(stack);
    if (t->opcode != 0x50d && t->opcode != 0x524)
        Tuple::Free(t->next);
    Tuple *src = t->srcs;
    t->srcs = 0;
    src->flags &= ~0x40u;
    Tuple::Free(t);
    return src;
}
