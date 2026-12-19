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
// @ 0x100e16d0 open 73% frame: the original has an ebp frame with a 4-byte local it never uses, and tests the mask with and eax, 0x1e; the build needs no frame and tests with test al, 0x1e
tagSYMBOL *Tuple::GetCallFeSym(Tuple *call)
{
    Tuple *src = call->src;
    if (src->kind == 4)
        return (tagSYMBOL *)src->sym;
    if (((1 << src->kind) & 0x1e) != 0) {
        tagSYMBOL *sym = src->sym->field_c->sym;
        if (sym && (sym->flags & 0x400))
            return sym;
    }
    return 0;
}

// Cut the range first..last out of its list, putting `where` in its place, and close the range into a
// ring of its own. (Byte-exact with one shared value not shared, the forced line: with it, c2 keeps
// where->prev in edi over the stores where the original reads it again.)
// @ 0x101789e0 forced cse L7#1 off
void Tuple::MoveRangeBefore(Tuple *first, Tuple *where, Tuple *last)
{
    if (where->prev)
        where->prev->next = last->next;
    if (last->next)
        last->next->prev = where->prev;
    where->prev = first->prev;
    first->prev = last;
    last->next = first;
    where->prev->next = where;
}
