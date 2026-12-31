// Tuples that stand for a call: the front-end symbol behind the call, and moving a range of tuples.
#include "tuple.h"

// The front end's symbol, as far as it is read here.
#pragma pack(push, 1)
struct tagSYMBOL {
    void *field_0;
    char *name;                                // +4
    char pad_8[0x3b - 0x8];
    unsigned flags;                            // +0x3b
};
#pragma pack(pop)

// An entry of a symbol list.
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

// The compiler's symbol as this code reads it.
struct tagSYM {
    int field_0;
    int field_4;
    int field_8;
    tagSYMLIST *field_c;                       // the front-end symbols it stands for
};

// The front-end symbol of a call's source operand: the operand's own symbol when it is a symbol operand
// (kind 4); else, for kinds 1 to 3, the first front-end symbol of the operand's symbol, when it has the
// flag 0x400; else nothing.
// @ 0x100e16d0 forced 0,1,6,2,5,3,4
tagSYMBOL *Tuple::GetCallFeSym(Tuple *call)
{
    Tuple *src = call->src;
    if (src->kind == 4)
        return (tagSYMBOL *)src->sym;
    unsigned mask = (1u << src->kind) & 0x1e;
    __assume(mask <= 0x1e); // Keep the full-width and before branching.
    if (mask) {
        tagSYMBOL *sym = src->sym->field_c->sym;
        if (sym && (sym->flags & 0x400))
            return sym;
    }
    return 0;
}

// The links of a tuple, read through accessors with an assertion after the read. It is always true and makes no code, but it
// keeps each result a variable of its own, which gives the original's registers. Plain reads need one register more.
static __forceinline Tuple *Prev(Tuple *t) { Tuple *prev = t->prev; __assume(t != 0); return prev; }
static __forceinline Tuple *Next(Tuple *t) { Tuple *next = t->next; __assume(t != 0); return next; }

// Cut the range first..last out of its list, putting `where` in its place, and close the range into a
// ring of its own.
// @ 0x101789e0 exact
void Tuple::MoveRangeBefore(Tuple *first, Tuple *where, Tuple *last)
{
    if (Prev(where))
        Prev(where)->next = ::Next(last);
    if (::Next(last))
        ::Next(last)->prev = Prev(where);
    where->prev = Prev(first);
    first->prev = last;
    last->next = first;
    Prev(where)->next = where;
}
