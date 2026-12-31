// build: ltcg
// Fixing up front-end tuples for ldobj arguments.
#include "tuple.h"

struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };


// Only what this file calls (include/tuple.h declares Copy with another type for the pool).

struct tagSYM {
    char field_0[8];
    unsigned char kind;                              // +8
    char field_9[0x18 - 9];
    void *field_18;
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    unsigned short flags;                            // +0xc
};
enum { KIND_INDIR = 6 };

extern TupleType g_103ea4cc;
Tuple *RdrTopStackDst(tagTUPSTACK *stack, int, TupleType type);
Tuple *RdrUnextract(tagTUPSTACK *stack, unsigned char *, unsigned char *);

// Tuple::Unlink as in src/tuple/splice.cpp: the link sees that it leaves ecx alone.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x101e1de0 exact
void RdrFixLdObjArgs(tagTUPSTACK *stack)
{
    Tuple *t = stack->tail;
    if (t->type.BaseType() == 6 || t->type.BaseType() == 7) {
        stack->tail = t->prev;
        Tuple::Unlink(t);
        Tuple *src = t->src;
        Tuple::UnlinkSrc(t, src);
        Tuple::Free(t);
        Tuple::InsertListAfter(stack->tail, src, 0);
        stack->tail = src;
        unsigned char a, b;
        RdrUnextract(stack, &b, &a);
        Tuple *value = RdrTopStackDst(stack, 0, g_103ea4cc);
        stack->tail = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertListAfter, stack->tail);
    }
}
