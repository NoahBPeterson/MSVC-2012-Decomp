class TupleType {
public:
    unsigned bits;
    // __forceinline: with a profile that leaves a call cold, `inline` alone is not enough.
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    int opcode;
    char field_c[0xc];
    Tuple *prev;                                        // 0x18

    static void FreeList(Tuple *list);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04
    Tuple *tail;                                        // 0x08
    int field_c;
    Tuple *list;                                        // 0x10
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};

extern TupleType g_103ea4cc;                            // no type
extern __declspec(thread) tagTUPSTACK *tls_108e8;       // the free stack entries

Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);

// RdrTupStackPop (0x10113740), inlined.
static __forceinline Tuple *PopStack(tagTUPSTACK **stack)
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
    s->next = tls_108e8;
    tls_108e8 = s;
    return list;
}

// @ 0x10176540 forced 0,1,2,4,6,7,8,9,10,11,13,3,12,14,15,5/21,19,20,16,22,17,18; counts entry=1000 bi@37.0=0:0:0 bi@49.0=0:0:0 fill; speed off; reg _p$1 eax; reg _next$1 ecx; reg _stack$1 edi
// RdrTopStackMerge (reader.obj): takes the values of the two top expressions and leaves the code of
// both, with the pending pre and post lists, in the lower one.
void RdrTopStackMerge(tagTUPSTACK **stack, Tuple **left, Tuple **right, int keepValues)
{
    if (!keepValues)
        *right = RdrTopStackDst(*stack, 0, g_103ea4cc);

    Tuple *tail = (*stack)->tail;
    tagTUPSTACK *pre = (*stack)->prelist;
    (*stack)->prelist = 0;
    tagTUPSTACK *post = (*stack)->postlist;
    (*stack)->postlist = 0;
    Tuple *code = PopStack(stack);

    if (!keepValues)
        *left = RdrTopStackDst(*stack, 0, g_103ea4cc);

    tagTUPSTACK *s = *stack;
    tagTUPSTACK *p = s->prelist;
    tagTUPSTACK *next;
    if (!p) {
        s->prelist = pre;
    } else if (pre) {
        for (;;) {
            next = p->next;
            if (!next)
                break;
            p = next;
        }
        p->next = pre;
    }
    if (post) {
        s = *stack;
        p = s->postlist;
        s->postlist = post;
        if (p) {
            for (;;) {
                next = post->next;
                if (!next)
                    break;
                post = next;
            }
            post->next = p;
        }
    }
    if (code) {
        Tuple::InsertListAfter((*stack)->tail, code, 0);
        (*stack)->tail = tail;
    }
}
