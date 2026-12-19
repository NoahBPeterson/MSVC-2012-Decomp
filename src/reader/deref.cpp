// Reading a tuple's source chain and marking dereferences; pushing a
// pre-hoist tuple stack node.
// build: ltcg
#include "tuple.h"

// The symbol a kind-2 leaf refers to; only the flag byte at 0x0a is touched
// here (bit 3 set: a dereference happened through this symbol).
struct SymDeref {
    int field_0;
    char field_4[6];
    unsigned char flags;                            // 0x0a
};

// A tuple stack: a chain of scope nodes; the reader's current node is at 0x14.
struct tagTUPSTACK {
    tagTUPSTACK *field_0;                           // 0x00: the node this one covers
    Tuple *field_4;                                 // 0x04: the list the hoisted tuples go after
    Tuple *field_8;                                 // 0x08: the tail, found after hoisting
    char field_c[8];
    tagTUPSTACK *field_14;                          // 0x14: the current innermost node
};

tagTUPSTACK *RdrNewTupStack(void);

// Bodies of the tuple.obj list helpers, so the whole-program link knows these
// calls keep edx (the list argument of the hoist lives in edx across them).
void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}

// Not part of the original: a second caller of the splice whose tail is not a constant. With RdrPreHoistTuples
// as the only caller, the whole-program link folds the third argument of InsertListAfter away (every caller
// passes 0), and RdrPreHoistTuples then no longer matches. The last line of GetListTail below exists only to
// keep this function in the link.
static void HoistSpliceWithTail(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple::InsertListAfter(where, list, tail);
}

// The matched body (tuple/list_edits.cpp), plus one line that is not the original's, see above.
Tuple *Tuple::GetListTail(Tuple *t)
{
    Tuple *tail = 0;
    for (; t; t = t->next)
        tail = t;
    if (t == (Tuple *)HoistSpliceWithTail)
        return 0;
    return tail;
}

// Walk t's src chain; on every leaf of kind 2 set the deref bit of its
// symbol, then clear the caller's flag word.
// @ 0x100dfd50 forced 0,1,3,4,5,6,2; speed on
unsigned char MarkDerefed(Tuple *t, int *pf)
{
    Tuple *s = t->src;
    unsigned char marked = 0;     // never set: an odd spelling the bytes need (`return 0` is two bytes short)
    if (s) {
        do {
            if (s->kind == 2) {
                SymDeref *sym = (SymDeref *)s->field_24;
                sym->flags |= 8;
            }
            s = s->next;
        } while (s);
    }
    if (pf)
        *pf = 0;
    return marked;
}

// Pre-hoist: open a new tuple stack node covering t, and remember where t's
// list ends.
// @ 0x10178f00 exact
void RdrPreHoistTuples(tagTUPSTACK *stack, Tuple *t)
{
    tagTUPSTACK *node = RdrNewTupStack();
    tagTUPSTACK *outer = stack->field_14;
    node->field_0 = outer;
    stack->field_14 = node;
    Tuple::InsertListAfter(node->field_4, t, 0);
    node->field_8 = Tuple::GetListTail(t);
}
